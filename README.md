# RetroSort

A Game Boy Advance shelf puzzle set in a neighborhood electronics shop. Sort nine kinds of old tech across three untimed stages. Put three identical items on one shelf to clear them. Empty the front row to bring the stock behind it forward.

| Button | Action |
| --- | --- |
| D-pad | Move by slot, or by shelf while carrying |
| A | Pick up, drop into the first free slot, or continue |
| B | Cancel and return to the original slot |
| L | Undo a move, including any stock it revealed |
| Select | Show controls |
| Start | Start or pause. While paused, R restarts and L returns to the title |

On the first board, pick up the blue rental case with A, press Right once, then press A again.

## Build and play

Install Python 3, Make and Just. Run `just sdk-install` and `just build`. Open `rom/retrosort.gba` in a GBA emulator or use `just run` with mGBA on macOS.

The cartridge uses freestanding C, ARM startup assembly, Zig and generated pixel art. Progress lasts for the current session. GitHub Actions builds a ROM and checksum. The browser player uses the latest stable release.

## Test

Run `make verify` with a host C compiler to replay the solutions and check undo. For `make test`, set `MGBA_CORE` to the mGBA libretro library or place it at `.tools/mgba_libretro.dylib`. The test drives the built cartridge with button presses and saves temporary native captures under `build/`.
