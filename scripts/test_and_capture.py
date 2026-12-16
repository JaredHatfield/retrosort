"""Drive mGBA via libretro, recording real video output."""

import ctypes as c
import os
from pathlib import Path
from PIL import Image

core = c.CDLL(os.getenv("MGBA_CORE", ".tools/mgba_libretro.dylib"))
callbacks = []


def bind(name, result, args, fn):
    callback = c.CFUNCTYPE(result, *args)(fn)
    callbacks.append(callback)
    getattr(core, "retro_set_" + name)(callback)


ptr, uint, size = c.c_void_p, c.c_uint, c.c_size_t


def env(cmd, data):
    if cmd == 10:
        assert c.c_int.from_address(data).value == 2
        return True
    return False


def video(data, w, h, pitch):
    global screen
    if data:
        screen = Image.frombytes(
            "RGB", (w, h), c.string_at(data, pitch * h), "raw", "BGR;16", pitch
        )


bind("environment", c.c_bool, [uint, ptr], env)
bind("video_refresh", None, [ptr, uint, uint, size], video)
bind("audio_sample", None, [c.c_short] * 2, lambda *_: None)
bind("audio_sample_batch", size, [ptr, size], lambda _, n: n)
bind("input_poll", None, [], lambda: None)
bind(
    "input_state", c.c_short, [uint] * 4, lambda port, dev, index, key: int(key in held)
)
core.retro_init()
rom = Path(os.getenv("TEST_ROM", "rom/retrosort.gba")).read_bytes()
if os.getenv("RETROSORT_VERSION"):
    assert ("RetroSort " + os.environ["RETROSORT_VERSION"]).encode() + b"\0" in rom
assert (sum(rom[160:190]) + 25) % 256 == 0
info = (ptr * 4)(None, c.cast(c.c_char_p(rom), ptr), len(rom), None)
core.retro_load_game.restype = c.c_bool
assert core.retro_load_game(info)


def run(key=-1, n=6):
    global held
    held = key if isinstance(key, tuple) else (key,)
    for _ in range(n):
        core.retro_run()


def tap(key):
    run(key)
    run()


run(n=25)
screen.save("build/title.png")
tap(3)
start = screen.tobytes()
tap(8)
tap(7)
tap(1)
assert screen.tobytes() == start
tap(8)
tap(7)
tap(8)
run(n=30)
assert screen.tobytes() != start
tap(10)
tap(3)
tap(11)
assert screen.tobytes() == start


def move(pos, target, carrying):
    width = 3 if carrying else 9
    for _ in range((target % width - pos % width) % width):
        tap(7)
    for _ in range((target // width - pos // width) % 3):
        tap(5)


for stage, line in enumerate(Path("scripts/solutions.txt").read_text().splitlines()):
    screen.save(f"build/stage{stage}.png")
    pos = 0
    data = iter(map(int, line.split()))
    for source, destination in zip(data, data):
        move(pos, source, False)
        tap(8)
        move(source // 3, destination, True)
        tap(8)
        run(n=25)
        # Find the yellow upper-left cursor corner after auto-placement.
        slots = [
            i
            for i in range(27)
            if screen.getpixel((6 + i // 3 % 3 * 78 + i % 3 * 24, 27 + i // 9 * 42))[0]
            > 230
        ]
        assert len(slots) == 1, (stage, source, destination, slots)
        pos = slots[0]
    screen.save(f"build/win{stage}.png")
    assert screen.getpixel((8, 55))[1] > 200
    tap(8)
assert (
    screen.crop((0, 0, 240, 120)).tobytes()
    == Image.open("build/title.png").crop((0, 0, 240, 120)).tobytes()
)
print("All stages cleared in mGBA")
