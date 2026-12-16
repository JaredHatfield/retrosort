# Working on RetroSort

Run commands from this directory. Use just sdk-install for the pinned build tools. Run make clean && make test after gameplay or art changes. Inspect the native captures in build/ at 240×160. Keep ROMs, tools and temporary captures out of commits.

- src/game.c owns the boards, transitions and undo history. Each stage has two row-major strings of 27 digits. Zero means empty. Keep scripts/solutions.txt in sync with one line per stage of zero-based source slot and destination shelf pairs.
- src/main.c draws Mode 4 frames and flips pages at VBlank. Drawing helpers assume in-bounds coordinates. Initialize writable state explicitly on boot.
- scripts/art.py generates the palette and sprites. Use original, unbranded silhouettes that read clearly on a handheld.
- Keep the D-pad spatial and repeat movement only. Test quick taps, cancellation, undo across reveals and full shelves.
- Publish releases only when requested.
