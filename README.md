# Circuit Cascade

A console puzzle game written in C++ for the Programming Fundamentals (CS1002) lab semester project at FAST NUCES Chiniot-Faisalabad.

Rotate and swap wire tiles on an 8x8 board to connect a power **source (S)** to one or more **batteries (B)**. When a circuit is completed, the powered tiles are scored and replaced with new random tiles. If the new tiles form another circuit, you get a **cascade** with a bigger multiplier.

**Gameplay video:** [LinkedIn](https://lnkd.in/p/dRtWKkks)

## How to play

Reach the target score before you run out of moves.

| Command | What it does |
|---|---|
| `R row col` | Rotate a tile a quarter turn clockwise (example: `R 4 2`) |
| `S row col U/D/L/R` | Swap a tile with its neighbour (example: `S 4 2 R`) |
| `H` | Hint: suggests a good move (limited, free) |
| `HELP` | Show the command list |
| `Q` | Quit the level (asks to confirm) |

Commands work in capital or small letters. Two tiles connect only when **both** have an open side facing each other. Yellow tiles are powered.

### Scoring

- Points for a stage = powered wire tiles x 10 x multiplier + 100 for each powered battery.
- The multiplier is the stage number (x1, x2, then x3 at most), with up to 10 stages per move.
- Winning gives a bonus of 10 points for every move left.
- The best 5 winning scores are kept in a high-score table (saved in `highscores.txt` in Phase 3).

### Levels

| Level | Name | Moves | Target | Hints |
|---|---|---|---|---|
| 1 | First Spark | 25 | 400 | 3 |
| 2 | Twin Cells | 22 | 1000 | 3 |
| 3 | Power Grid | 20 | 1800 | 2 |

## The two programs

The project was built in two phases, and both versions are included.

- **Phase 2 (`PH2_...cpp`)**: the whole game inside a single `main()`. No functions, no global variables, no files.
- **Phase 3 (`PH3_...cpp`)**: the same game rebuilt with 31 small functions (each with one job), a short `main()`, and a high-score file. The file is loaded all or nothing: if `highscores.txt` is damaged, the program prints a warning and starts with an empty table instead of loading half of it.

### What it uses

- Plain C++ with arrays and character arrays. No `string`, `vector`, classes or pointers.
- A queue-based search (breadth-first search) to find every tile that receives power.
- Weighted random tile generation and a stage loop for cascades.
- A hint system that tries every rotate and swap on a copy of the board.
- File input and output with `fstream`, including checking every value before using it.

## Build and run

**Visual Studio:** create an empty C++ console project, add one of the `.cpp` files, and run it (Ctrl+F5).

**g++ (Linux, macOS, or Windows with MinGW):**

```
g++ -Wall -Wextra PH3_26F-0709_Rayan-Zahid.cpp -o circuit-cascade
./circuit-cascade
```

The game uses colour escape codes. On old Windows consoles you may need to enable ANSI colours.

`highscores.txt` is created in the folder you run the program from, and is read the next time you start the game.

## Testing

The code includes four built-in test boards (set `DEV_TEST` to 1 to 4 near the top of the file; keep it at 0 to play normally). The project was tested with planned tests for names, menus, start boards, bad commands, scoring, hints, win and loss, a full high-score table, quitting, and nine file cases (no file, valid, unsorted, empty, wrong count, bad number, too many entries, bad level, and restart).

## Authors

- Muhammad Rayan Zahid (26F-0709)
- Kashifa Arif (26F-0573)

BCS-1B, FAST NUCES Chiniot-Faisalabad. Course instructor: Nimra Khalid.

## Note on AI use

AI assistance was used as a coding helper and learning aid, as allowed by the course. The design, testing and report were done by the authors.
