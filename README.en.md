# Read You Like a Book

A demo about how a machine learns to read you: you play rock-paper-scissors against the computer while
**five prediction models watch every move**. A match is 60 rounds. At the end it tells you how often the
best model read you correctly, and files your readability onto a leaderboard — the easier you are to
predict, the higher you rank.

中文版：[README.md](README.md)

There is no neural network in here, only counting: what you play, what you play after a given move,
what you do after winning and after losing. Yet over 300 rounds it reads a fixed pattern (an R→P→S cycle,
"win and repeat") at 95–99%, while a truly random player stays around 30%.
**The gap is not in the machine, it is in the player being read.**

## What is in this repository

| Path          | Contents                                                       |
| ------------- | -------------------------------------------------------------- |
| `mindreader/` | this project: program, sources, tests, build scripts            |
| `examples/`   | raylib exercises for beginners, see `examples/example.md`       |
| `main.cpp`    | minimal raylib window, scratch file                             |
| `build/`      | output of the VS Code build task                                |

## How to play

Double-click `mindreader/mindreader.exe` (or run `mindreader.exe` from a shell opened in `mindreader/`).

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
- **Your name is the save key.** Play again with the same name and the machine continues from what it
  already knows — the play screen then shows
  `MEMORY: this machine has already watched you for N rounds`.

## The five models

| Model     | What it assumes                             | How it guesses                                                       |
| --------- | ------------------------------------------- | -------------------------------------------------------------------- |
| BASELINE  | nothing                                     | always ROCK, the 33% anchor                                          |
| FREQUENCY | you repeat whatever you play most           | your most played move                                                |
| MARKOV-1  | your next move depends on your last         | most common move after "played X"                                    |
| MARKOV-2  | it depends on your last two                 | most common move after "played X then Y"                             |
| REACT     | winning and losing bring out different yous | counted separately for "after X and won" / "after X and did not win" |

**How the machine moves**: each round every model makes a guess; the machine goes by the one with the
most hits so far and plays the counter to it.

**How you are scored**: the result screen shows the **best hit rate** of any model (hits / trials).

| Hit rate | Verdict                                              |
| -------- | ---------------------------------------------------- |
| ≥ 50%    | `PREDICTABLE. you have a tell.`                      |
| 40–49%   | `SOMEWHAT READABLE. a pattern is forming.`           |
| < 40%    | `UNREADABLE. the machine never got a handle on you.` |

## How it works inside

One sentence: **count how the player has been playing into a few tables, then take the largest entry each round.**
No weights, no training step.

### The five count tables

A player's whole state is one `Profile`: 3 (move counts) + 9 (1st-order transitions) + 27 (2nd-order) + 9
(after a win) + 9 (after anything else) = 57 integers, plus `rounds`. Each round does one `+= 1`; that is
how the model gets more accurate.

### Backoff

When a context has too few samples, fall back one level instead of guessing blindly:

`MARKOV-2` → `MARKOV-1` → `FREQUENCY` → `ROCK`

A stripped-down version of backoff in language models. `BASELINE` never falls back: it always says `ROCK`,
the 33% calibration anchor.

### The meta layer

Every round all five predictors guess and all five are graded (hit +1 / trial +1). The machine trusts the
one with the most hits so far and plays the counter to its guess — under 0-1 loss that is Follow-the-Leader
in its plainest form: "most hits" is "fewest mistakes".

### Saving

The `Profile` is serialised as readable text (first line `PROFILE 1`, then one row of counts per line) and
stored under the player's name. Play again with the same name and the tables are loaded and keep growing —
"the machine reads you" simply means these 57 counters go up.

## Why there is no machine learning here

| It has                                       | It has not                         |
| -------------------------------------------- | ---------------------------------- |
| integer increments and argmax                | neurons, weights, gradients        |
| online accumulation (updated every round)    | a dataset, offline training        |
| one table of 57 integers                     | an ML framework, GPU, model files  |

It learns in the online-learning sense — adapting to an opponent who changes — not in the deep-learning
sense. That is the point of the demo: reading you does not require model capacity.

## Measured numbers

Three fixed behaviours in `mindreader/tests/test_core.cpp`, 300 rounds each:

| Player behaviour                | Best model            | Hit rate      |
| ------------------------------- | --------------------- | ------------- |
| fixed R→P→S cycle               | MARKOV-1 / 2 / REACT  | 298/300 = 99% |
| win and repeat, lose and shift  | REACT                 | 292/300 = 97% |
| uniform random                  | BASELINE              | 106/300 = 35% |

Why 35% and not 33% for the random player? At n=300 the standard error is about 2.7 points, so the 2σ band
around 33% is 28–39% — random play sits inside the noise, while 97–99% is nowhere near it.

## Implementation notes

- **Layering**: `mindreader/src/core.cpp` does not include raylib. All five predictors, save/load and
  leaderboard ordering are covered by a console test (2 s, no window, no GPU); the graphics layer only
  renders and reads input.
- **Dependency-level debugging**: here `DirectInput8Create` returns `E_FAIL`; GLFW treats that as fatal, and
  raylib then reads the leftover GLFW error through `glfwGetError(NULL)` and concludes the OpenGL context
  never became current. The patch and rebuild steps are in `mindreader/third_party/PATCH.md`.
- **Header hygiene**: `<windows.h>` macros (`Rectangle`, `CloseWindow`, `DrawText`) collide with raylib's
  names, so Windows API calls live only in `mindreader/src/win_util.cpp`.
- **Observability without a console**: `-mwindows` gives no stdout, so raylib's trace callback writes
  `mindreader/run.log` and a fatal error pops a MessageBox.

## Known trade-offs

1. The trusted model is picked by **hit count**, the score is a **hit rate**: early on a model with 1/1
   beats one with 30/50, so the first rounds are not accurate. A rate with Laplace smoothing would help.
2. Quitting with `ESC` mid-match does not save; only reaching the result screen writes to disk.
3. Counts never decay, so old habits keep outweighing new behaviour — there is no time discount.

## Where the data lives

| File                                      | Contents                                                                                       | Overwritten                       |
| ----------------------------------------- | ---------------------------------------------------------------------------------------------- | --------------------------------- |
| `mindreader/data/players/<name>.txt`      | that player's full count matrices (`PROFILE 1` format), carried across matches and never reset | only once, on the result screen   |
| `mindreader/data/leaderboard.csv`         | `name,best hit percent,total rounds`, sorted by hit rate                                       | updated at the end of every match |
| `mindreader/run.log`                      | raylib log of the most recent launch (generated at runtime, not in the repo)                   | **rewritten on every launch**     |
| `mindreader/data/`, `data/players/`       | created on first run                                                                           | —                                 |

To start over from scratch: close the game and delete `mindreader/data/players/<your name>.txt`.

## Building from source (Windows)

The repo ships raylib's headers only — **not** `mindreader/third_party/raylib-6.2-patched/lib/libraylib.a`, the 2.9 MB static library.
The first thing after cloning is to rebuild it by following `mindreader/third_party/PATCH.md`, then run:

| Script                        | Needs                                  | Output                           |
| ----------------------------- | -------------------------------------- | -------------------------------- |
| `mindreader/build.bat`        | MinGW g++ + the rebuilt raylib library | `mindreader/mindreader.exe`      |
| `mindreader/build_test.bat`   | MinGW g++ only (no graphics)           | `mindreader/tests/test_core.exe` |

If g++ is not on PATH, `set GXX=C:\path\to\g++.exe` in the same shell before running either script.
