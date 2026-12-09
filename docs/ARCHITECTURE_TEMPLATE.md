# ARCHITECTURE.md — Project 3

Copy this file to `ARCHITECTURE.md` in the root of your team's repository. In the full-agent
weeks the assistant can write a lot of code; this file is where **you** say what the program
is, and it is what a TA reads your code against (and what the P3 oral defense, if you are
invited to one, asks about). Keep it short and true. Update it when the
design changes, and say why.

## 1. The picture in one paragraph

(What the program does and how its parts fit together, in plain words. Someone who has not
seen the code should be able to say where a falling piece is handled and where a full row is
removed.)

## 2. Modules

One row per header/source pair (and `main.cpp`). "Owns" means: allocates it and gives it back.

| Module (files) | Its one job | Public functions or classes (names only) | Owns | Depends on |
|---|---|---|---|---|
| | | | | |
| | | | | |
| | | | | |
| | | | | |

## 3. Who owns each block of heap memory

For every `new` or `new[]` in the program: which class or function allocates it, which one
frees it, and on which paths (restart, quit, a copy, an assignment).

| Block | Allocated in | Freed in | Copied how |
|---|---|---|---|
| | | | |

## 4. The Rule of Three in this program

Which class or classes need all three, and why. For each: write one sentence about what
the copy constructor does, what the assignment does about the old block and about `a = a`,
and what the destructor frees. Name the tests that fail if each of the three is wrong.

## 5. Decisions and alternatives

For each decision that someone could reasonably have made differently: what you chose, what
else you considered, and why you chose as you did. (How a piece is represented. Where the game
rules live and why they never print. How gravity is timed. How the next-piece queue is stored.
Where the high-score file is read and written.)

| Decision | We chose | We rejected | Why |
|---|---|---|---|
| | | | |

## 6. Approved C++11 features we use (at least three)

| Feature | Where | Why it helps there |
|---|---|---|
| | | |

## 7. What an assistant wrote, and what we changed

A short honest list: the parts of the program an assistant wrote, and for each, what you read,
changed or rejected. The details go in `AI_LOG.md`.

## 8. What we would do differently

(Written in week 15.)
