# Desktop Aquarium

A small idle game for Windows 10 and 11 (64-bit). The aquarium lives on your desktop, behind the icons. Fish drop coins, you collect them by moving the mouse over them, and the money buys better fish, upgrades and more aquariums.

![The aquarium with the shop open](pictures/preview.jpg)

- One portable `.exe`, nothing to install, no network code
- Ctrl + left click to feed and use the shop; other clicks go to the desktop as usual
- Several monitors, each with its own aquarium
- Fish keep living while the game is closed

See [How to play](How%20to%20play.txt).

## Building

The game is cross-compiled on Linux with mingw-w64 (posix threads). On Debian or Ubuntu:

    sudo apt install g++-mingw-w64-x86-64-posix
    ./build.sh

This makes `DesktopAquarium.exe`. Run it with `--window` to play in an ordinary window.

## Tests

The rules in `game.h` have no Windows code, so they can be tested anywhere:

    g++ -std=c++17 -O2 -o test test.cpp && ./test
    g++ -std=c++17 -O2 -DAQ_TEST_NUMBERS -o test-old test.cpp && ./test-old

The second command runs the older rule tests, which use the simpler numbers in `test-numbers.inc`.

## Files

| File | What it holds |
|---|---|
| `game.h` | Rules, prices, upgrades, saving. The tables at the top are easy to change. |
| `art.h` | All the drawings, made in code |
| `main.cpp` | The Windows part: desktop placement, mouse, shop, tray menu |
| `test.cpp`, `test-numbers.inc` | Rule tests |
| `gallery.cpp` | Draws every fish, for the pictures in `pictures/` |
| `fakeshell-test.cpp` | A stand-in for the Windows desktop, for testing under Wine |
| `make-spreadsheet.py` | Makes the spreadsheet of all fish numbers from `game.h` (needs `openpyxl` and `Pillow`) |
| `build.sh`, `app.*` | Build script, icon and Windows settings |
