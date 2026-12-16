PY = .venv/bin/python
ZIG = $(PY) -m ziglang
ROM = rom/retrosort.gba
GENERATED = build/version.h build/game.elf build/art.h build/art.h.tmp $(ROM)
.PHONY: all assets test clean verify FORCE
all: $(ROM)
assets: build/art.h
build/art.h: scripts/art.py scripts/font.py
	mkdir -p build
	$(PY) scripts/art.py > $@.tmp && mv $@.tmp $@
# The ref can change without any source timestamps changing.
$(ROM): FORCE build/art.h
	$(PY) scripts/version.py
	$(ZIG) cc -target arm-freestanding-eabi -mcpu=arm7tdmi -O2 -Ibuild -Isrc -Wl,-T,src/gba.ld src/boot.s src/*.c -o build/game.elf
	mkdir -p rom
	$(PY) scripts/pack.py
verify:
	mkdir -p build
	cc -std=c99 -Wall -Werror -Isrc scripts/verify.c src/game.c -o build/verify
	build/verify
test: all verify
	$(PY) scripts/test_and_capture.py
clean:
	for file in $(GENERATED); do if test -f "$$file"; then unlink "$$file"; fi; done
