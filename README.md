# Interactive-GoL

A C implementation of Conway's Game of Life on a 100x30 ASCII board (100 columns, 30 rows), driven by an interactive shell, with save/load support.

## Project structure

```
Interactive-GoL/
├── Makefile
├── README.md
├── main.c            # entry point, argument handling
├── include/          # headers (.h)
│   ├── board.h       # Board type and cell access
│   ├── life.h        # neighbor counting and next-generation computation
│   ├── shell.h       # command parsing and dispatch
│   ├── file_io.h     # load and save
│   ├── stats.h       # report printed by the stats command
│   └── ui.h          # full-screen ncurses interface (-n)
├── src/              # sources (.c)
│   ├── board.c
│   ├── life.c
│   ├── shell.c
│   ├── file_io.c
│   ├── stats.c
│   └── ui.c
├── saves/            # example save files (see "Example boards")
└── build/            # object files (.o), created by make, not versioned
```

Sources include headers by name only (`#include "board.h"`); the compiler finds them through `-Iinclude`.

## Build

```
make            # builds ./game_of_life (object files go to build/)
make clean      # removes the build/ folder
make fclean     # removes the build/ folder and the binary
make re         # rebuilds everything from scratch
```

Without `make`:

```
gcc -Wall -Wextra -std=c99 -Iinclude -o game_of_life main.c src/*.c
```

## Usage

```
./game_of_life              # start with an empty board, plain shell
./game_of_life [file]       # load the board from [file], plain shell
./game_of_life -n [file]    # full-screen ncurses interface
```

If `[file]` does not exist, the board starts empty and the file is created on the first `save`.

### Full-screen mode (`-n`)

With `-n` the board is drawn in the center of the screen and redrawn in place, so nothing scrolls. Type a command in the input box at the bottom and press Enter. `compute n` redraws the board after every generation, so you see the cells move; press `Esc` to stop it early.

- The command output appears on the message line, or in a box when it has several lines. Press any key to close the box.
- Arrow keys scroll the view when the terminal is smaller than the board (it needs 102 x 36 to show everything).
- `Esc` (when no command is running) or `exit` quits and restores the terminal.
- Dead cells are blank in this mode; the commands are the same as in the plain shell.

The plain shell (without `-n`) keeps the old behavior: each command prints its output in the terminal.

### Example boards

Load one with `./game_of_life saves/<name>.save`, then alternate `compute` and `display`.

| File | Content | What to expect |
|---|---|---|
| `blinker.save` | One blinker | Oscillates with period 2 |
| `glider.save` | One glider | Moves one cell diagonally every 4 ticks, back to its start after `compute 1200` |
| `oscillators.save` | 2 pulsars, a pentadecathlon, a toad, a beacon, a blinker and 4 still lifes | Back to the same board every 30 ticks |
| `spaceships.save` | 10 spaceships (LWSS, MWSS, HWSS) on 4 lanes, going left or right | They cross the edges and are back to their start after `compute 200` |
| `gosper_gun.save` | A Gosper glider gun and an eater | Fires one glider every 30 ticks; the eater destroys each glider, so it runs forever |
| `r_pentomino.save` | 5 cells in the middle of the board | Chaotic growth, then stable from tick 393 (48 cells) |
| `acorn.save` | 7 cells in the middle of the board | Chaotic growth, then stable from tick 1104 (85 cells) |
| `soup.save` | Random board, 885 alive cells (about 30%) | Crowded simulation, stable from tick 912 (99 cells) |
| `animation.save` | A Gosper glider gun, a pulsar and a toad | Good for watching with `-n`: the gun fires a glider every 30 ticks, the pulsar pulses; `compute 100` ends at 125 cells |

"Stable" means that only still lifes and period-2 oscillators are left. These numbers depend on the board size (100x30, wrapped).

### Commands

| Command | Description |
|---|---|
| `add x y` | Bring the cell at `(x, y)` to life |
| `del x y` | Kill the cell at `(x, y)` |
| `display` | Print the board (`#` alive, `.` dead) |
| `compute n` | Simulate `n` generations (`n` >= 1) |
| `save [file]` | Save the board (to `[file]`, the launch file, or `game_of_life.save`) |
| `stats` | Print a report about the board (generation, population, next tick) |
| `help` | List the commands |
| `exit` | Quit the program |

Coordinates are 0-indexed: `x` is the column (`0` to `99`, left to right) and `y` is the row (`0` to `29`, top to bottom). `(0, 0)` is the top-left corner. The board is wrapped: a pattern that leaves the board on one side comes back on the opposite side.

### Save file format

The full grid: 30 lines of 100 characters, `#` for alive and `.` for dead, same as `display`.

### Example

```
> add 10 10
> add 11 10
> add 12 10
> compute 1
> display
> save blinker.save
> exit
```
