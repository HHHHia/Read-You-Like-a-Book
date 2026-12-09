# Read You Like a Book (mindreader)

The program, sources, tests and build scripts live in this folder. Gameplay, the five models, the
algorithm, the measured numbers and the known trade-offs are documented in the repository's root
[README.en.md](../README.en.md).

## How to play

Double-click `mindreader.exe` in this folder (or run `mindreader.exe` from a shell opened here).

| Screen      | Controls                                                       |
| ----------- | -------------------------------------------------------------- |
| Title       | `ENTER` to start                                               |
| Name        | type a name (≤18 chars, ASCII letters, digits and symbols only, no `,`), `ENTER` to confirm |
| Play        | `R` / `P` / `S`, or click one of the three buttons on the left |
| Result      | `ENTER` play again　`L` leaderboard　`ESC` quit                |
| Leaderboard | `ESC` back to result                                           |

- After each move the game pauses 0.85 s to show "you played / the machine played / who won", then
  advances to the next round automatically.
- The **MODELS** panel on the right is live: each model's hit rate so far and what it is guessing
  for this round. The highlighted row is the model the machine is actually trusting right now.

## Building from source (Windows)

This folder ships raylib's headers only — **not** `third_party/raylib-6.2-patched/lib/libraylib.a`,
the 2.9 MB static library. Rebuild it by following `third_party/PATCH.md`, then run:

| Script           | Needs                                  | Output                |
| ---------------- | -------------------------------------- | --------------------- |
| `build.bat`      | MinGW g++ + the rebuilt raylib library | `mindreader.exe`      |
| `build_test.bat` | MinGW g++ only (no graphics)           | `tests/test_core.exe` |

If g++ is not on PATH, `set GXX=C:\path\to\g++.exe` in the same shell before running either script.
