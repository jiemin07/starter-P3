# Project 1 — Minesweeper (fixed-size board)

**Weight:** 15% of your final grade. **Individual work.** **Due:** end of
week 7 (you start in week 4). **AI phase:** the phase follows the calendar —
explainer only in weeks 4–6, pair programmer from week 7 — see `AI_LOG.md`
and `AI_RULES.md`. Submission is `git push` to your own repository **`starter-P1`**
(set up in week 4's lab) — nothing you haven't pushed exists as far as
grading is concerned.

This is the first project of the semester. The rules are the classic game
you already know: a grid of hidden cells, some of them mines, and you
reveal cells one at a time until either you reveal a mine (you lose) or
you've revealed every cell that isn't one (you win).

---

## Before you start

Read this whole document once before writing any code. The **function
list** in §3 is not a suggestion — it's what gets checked against your
submission, function by function, so build toward it directly rather than
writing one big `main()` and refactoring later.

**Constraints, on top of the course-wide ones in `AI_RULES.md`:**

- **No `class` or `struct`.** Those aren't taught until week 11. Board
  state is several separate arrays, not one array of records — see §2.
- **No 2-D array syntax (`T board[H][W]`), and no arrays passed as
  function parameters.** Array-to-pointer decay — the rule that explains
  *why* arrays behave the way they do when passed to a function — isn't
  taught until week 7, when this project is nearly finished, and the
  course checker still flags both in P1 after that. Instead, your board
  arrays are declared at **file scope** (outside any function, `static`
  for internal linkage — this is week 4 Lecture 2's own "`static` at file
  scope" topic), so every function can read and write them directly
  without receiving them as a parameter at all.
- **Recursion is required**, specifically for the flood-fill reveal (§3,
  `reveal_cell`). You'll have met recursion itself in week 5 (definition,
  factorial, Fibonacci, Hanoi, GCD) before you ever write this function —
  but don't attempt `reveal_cell` until week 6 Lecture 2, which is
  deliberately built around this exact function as its motivating example
  for *applying* recursion to a real, two-dimensional problem, including
  the call-stack mechanics (stack frames, stack overflow, watched live in
  the debugger) that week 5 left out on purpose. This is the one place in
  the project where a loop-based rewrite of the *required* function does
  not satisfy the spec, even if it produces the same output. An iterative
  flood fill (with your own stack/queue) is impressive but not what's
  being checked here, and building one means reaching for containers this
  course doesn't teach yet.
- **Controls reuse Lab 0's keyboard model exactly** — `platform::RawMode`,
  the non-blocking `key_pressed()`/`read_key()` loop, arrows/WASD to move.
  You've already used this once, in week 1's Lab 0 `src/main.cpp`, to
  walk a `@` around a room; this project is the same input mechanism
  pointed at a cursor on the Minesweeper grid instead. You don't need to
  understand *how* `platform.h` works internally (that's week 12's RAII
  lecture) — same as Lab 0, just call the functions. See §4.
- Everything else from `AI_RULES.md` still applies: C++14 only, no STL
  containers, no smart pointers, no `<algorithm>`, no lambdas, no
  exceptions.

---

## 1. The board

A **fixed** 9×9 grid with **exactly 10 mines**, placed uniformly at random
each time the game starts. This exact size and mine count are part of the
spec, not a suggestion — grading compares your output format against a
reference run of this exact configuration, so don't make it configurable
at runtime or change the numbers.

Rows and columns are both numbered `0`–`8`. A cell's **adjacent mine
count** is how many of its up to 8 neighbors (including diagonals) are
mines — the number classic Minesweeper prints once you reveal a safe cell.

---

## 2. Board state — four parallel arrays, not one array of records

Since neither `struct` nor `class` is available yet, track each cell's
state in four separate flat arrays, all the same size, all indexed the
same way:

```cpp
static const int BOARD_WIDTH  = 9;
static const int BOARD_HEIGHT = 9;
static const int MINE_COUNT   = 10;
static const int CELL_COUNT   = BOARD_WIDTH * BOARD_HEIGHT;

static bool is_mine[CELL_COUNT];
static bool revealed[CELL_COUNT];
static bool flagged[CELL_COUNT];
static int  adjacent_mines[CELL_COUNT];
```

Cell `(row, col)` always lives at the same index in all four arrays:
`row * BOARD_WIDTH + col` — a flat, row-major layout, the same idea
you'll see formalized as "2-D arrays as a flat row-major buffer" in week
9. `cell_index()` in §3 is the one function that does this conversion;
every other function calls it rather than repeating the arithmetic.

---

## 3. Required functions

Implement all of these, with these exact names and signatures. Grading
checks your submission against this list function by function, then
checks the finished game's behavior end to end.

| Function | Signature | Job |
|---|---|---|
| `cell_index` | `int cell_index(int row, int col)` | Converts `(row, col)` to its flat array index. |
| `in_bounds` | `bool in_bounds(int row, int col)` | True if `(row, col)` is a real cell on the board. |
| `place_mines` | `void place_mines()` | Scatters exactly `MINE_COUNT` mines at random, no duplicates. |
| `compute_adjacent_counts` | `void compute_adjacent_counts()` | Fills `adjacent_mines[]` for every non-mine cell. Must run after `place_mines`. |
| `initialize_board` | `void initialize_board()` | Resets all four arrays, then calls `place_mines` and `compute_adjacent_counts`. |
| `reveal_cell` | `void reveal_cell(int row, int col)` | **Recursive.** Reveals `(row, col)`. If it has zero adjacent mines, also reveals its neighbors (which may cascade further) — the flood fill. Does nothing if the cell is already revealed or is flagged. |
| `toggle_flag` | `void toggle_flag(int row, int col)` | Flips whether `(row, col)` is flagged. Does nothing on an already-revealed cell. |
| `check_win` | `bool check_win()` | True once every non-mine cell has been revealed. |
| `print_board` | `void print_board(bool reveal_all, int cursor_row, int cursor_col)` | Prints the current board, with `[X]` brackets around the cell the cursor is on instead of the usual ` X ` spacing. `reveal_all` is true only at game over, to show every mine regardless of what was actually uncovered. |
| `main` | `int main()` | Ties it together: `initialize_board()` once, a `platform::RawMode` guard, then a non-blocking key-read loop — redraw, read a key if one is waiting, move the cursor or dig/flag/quit, check for a loss or a win. |

**On `reveal_cell` specifically:** it should mark the cell revealed
unconditionally (unless already revealed/flagged), and only recurse into
its neighbors when the cell's own `adjacent_mines` count is exactly zero.
A cell with one or more adjacent mines is still revealed (so its number
shows) — it just doesn't cascade any further. That's the boundary of a
flood-filled region.

**On the loss check in `main`:** after handling the `Space` (dig) key,
check whether the cell the cursor was on is *both* `revealed[]` and
`is_mine[]` — not `is_mine[]` alone. A flagged mine that a player tries
to dig should be protected by the flag (per `reveal_cell`'s own rule)
and must not end the game; checking `is_mine[]` by itself would
incorrectly declare a loss on a cell that was never actually revealed.

---

## 4. Controls and output format

Same input model as Lab 0, not `std::cin`:

```cpp
platform::RawMode raw;          // set up once, like Lab 0
platform::show_cursor(false);
platform::clear_screen();
while (running) {
    platform::cursor_home();
    print_board(false, cursor_row, cursor_col);
    if (!platform::key_pressed()) {
        platform::sleep_ms(16);
        continue;
    }
    const int key = platform::read_key();
    // ... move the cursor, or dig/flag/quit, depending on key ...
}
```

A cursor (two `int`s, e.g. `cursor_row`/`cursor_col` local to `main`)
starts in the middle of the board and moves with the arrow keys or
WASD, exactly like Lab 0's `@`. Two new keys on top of Lab 0's set:

| Key | Action |
|---|---|
| Arrow keys / `w` `a` `s` `d` | Move the cursor (clamped to the board edges). |
| `Space` | **Dig** — reveal the cell the cursor is on. |
| `f` | **Flag** — flag/unflag the cell the cursor is on (toggles). |
| `q` / `Esc` | Quit immediately. |

(The keys are the lower-case letters, and the checker sends those; you may also
accept the upper-case letters.)

There's no "invalid input" case the way `std::cin` had one — an
unrecognized key is simply ignored (a `default:` case in your `switch`,
same as Lab 0's own key-handling switch already does), and the cursor
can never move off the board because you clamp it, not because you
reject a bad coordinate after the fact.

Print the board every frame, with column numbers across the top and row
numbers down the left side. Use these symbols, and bracket whichever
cell the cursor is currently on:

| Symbol | Meaning |
|---|---|
| `.` | Hidden, unrevealed, unflagged. |
| `F` | Flagged. |
| *(blank space)* | Revealed, zero adjacent mines. |
| `1`–`8` | Revealed, that many adjacent mines. |
| `*` | A mine — shown only when the game is over (`reveal_all`). |
| `[X]` instead of ` X ` | The cursor is on this cell — `X` is whichever symbol above already applies. |

A real captured sequence (fixed mine layout, for reproducibility) —
cursor starts at `(4,4)`, presses `Space` there (2 adjacent mines, no
cascade), moves to `(8,0)` and presses `Space` again (0 adjacent mines —
flood fill):

```
    0  1  2  3  4  5  6  7  8
0   .  .  .  .  .  .  .  .  .
1   .  .  .  .  .  .  .  .  .
2   .  .  .  .  .  .  .  .  .
3   .  .  .  .  .  .  .  .  .
4   .  .  .  . [2] .  .  .  .
5   .  .  .  .  .  .  .  .  .
6   .  .  .  .  .  .  .  .  .
7   .  .  .  .  .  .  .  .  .
8   .  .  .  .  .  .  .  .  .

    0  1  2  3  4  5  6  7  8
0   .  .  .  .  .  .  .  .  .
1   .  .  .  .  .  .  .  .  .
2   .  .  .  .  .  .  .  .  .
3   .  .  .  .  .  .  .  .  .
4   .  .  .  .  2  .  .  .  .
5   .  .  .  .  .  .  .  .  .
6   .  .  .  .  2  1  2  .  .
7   1  1  1  1  1     1  .  .
8  [ ]                1  .  .
```

Exact spacing/labels beyond the symbol table (the status line at the
bottom, say) are your call — grading checks the symbols and the game
logic behind them, not whitespace.

---

## 5. Win and loss

- **Loss:** the player digs a cell that is a mine. Reveal the whole board
  (`print_board(true, cursor_row, cursor_col)`) and print a clear
  game-over message, then end the program.
- **Win:** every non-mine cell has been revealed (`check_win()` returns
  true) — check this after every successful dig. Reveal the whole board
  and print a clear win message, then end the program.
- **Quit (`Q`/`Esc`):** end the program immediately, no win/loss message
  needed beyond acknowledging the quit. Remember to
  `platform::show_cursor(true)` before returning — same as Lab 0 — so
  the player's terminal isn't left with a hidden text cursor.

---

## 6. What's NOT required (but fine if you want the practice)

None of these affect your grade — they're here so if you finish early
and want to keep going, you have somewhere to point that energy:

- **First-click safety** (never placing a mine under the very first cell
  a player reveals) — real Minesweeper does this, but it means deferring
  `place_mines()` until after the first command, which reorders your game
  flow. Nice, not required.
- A results/best-time tracker across multiple games in one run.
- Reading the board size or mine count from a command-line argument
  instead of a fixed `const int` — still no runtime resizing, just a
  different way to set the same compile-time-flavored constants.

Do **not** reach for a `class`/`struct`, a 2-D array, or an array
parameter to implement any of the above — the constraints in this
document apply to extensions too.

---

## 7. Submission

Push to your `starter-P1` repository on Gitea (`git push`), same as every
other submission in this course. **A push after the deadline is ignored:** the commit that is graded is the last one you pushed before the deadline (Saturday midnight, UTC+8, of the week it is due). **Keep the whole project in `src/main.cpp`:**
the four arrays of §2 and every function of §3, with the names and
signatures given there. The checker compiles that one file together with its own
tests, so the project must be that single file; the existing `game` build target
(`cmake --preset debug && cmake --build --preset debug`,
`./build/debug/bin/game`) already points at it, and the starter repo's
`CMakeLists.txt` doesn't need to change for this project. You will split a
project into header and source pairs in P2.

Also required with your submission:

- **`AI_LOG.md`**, filled in honestly (`docs/AI_LOG_TEMPLATE.md`). It is
  a log of the key prompts you gave the assistant and the responses it
  gave back. P1 starts in the *explainer only* phase (weeks 4–6) — the
  prompts should be you asking the assistant to explain a concept or a
  compiler/sanitizer message, not asking it to write code, since none of
  that code should exist in your submission. A log that claims the
  assistant never said anything wrong or confusing earns nothing.

Before you submit, build with the `strict` preset and make sure it's
clean — that's what grading actually runs:

```bash
cmake --preset strict && cmake --build --preset strict
```

## The course checker

Your TA runs the course's checker on your repository (at least at the deadline).
You set nothing up and need to know nothing about how it works: a ✓ or ✗ with a short
message appears next to the commit it checked on Gitea. It builds your project with the
`strict` preset and tests the functions in §3 against the exact names in §2 and §3, then
plays the game with a script of key presses, so a name or signature that differs from
this document is reported as a ✗. See "The course checker" in the starter's `README.md`.
