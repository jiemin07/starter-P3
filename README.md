# Principles of Computer Programming (2440099) — C++ Course Starter Project

Everything you need to build, run, debug and test C++ in this course. You never
push to this repository: you clone it, switch `origin` to a repository of your own and
push, and you do that again for every project. Your repositories are called `starter`
(the lab), `starter-P1`, `starter-P2` and `starter-P3`; `docs/SETUP_WSL2.md` step 5 and
`docs/GIT_BASICS.md` show the three steps.

## Quick start

```bash
cmake --preset debug          # configure
cmake --build --preset debug  # compile
ctest --preset debug          # run the tests
./build/debug/bin/game        # play the Lab 0 demo
```

First time on this machine? Read **[docs/SETUP_WSL2.md](docs/SETUP_WSL2.md)** first.

## What is in here

```
CMakeLists.txt          build description  (add your .cpp files here)
CMakePresets.json       the three build configurations
AI_RULES.md             the C++ subset your AI assistant must obey
include/platform.h      non-blocking keyboard input, screen clearing
include/tiny_test.h     the course's 60-line test harness
src/grid.{h,cpp}        worked example: a class that owns memory correctly
src/main.cpp            Lab 0 demo: walk an @ around a room
tests/test_grid.cpp     worked example: how to test a class that owns memory
docs/SETUP_WSL2.md      install instructions
docs/GIT_BASICS.md      git from zero — for anyone who has never used it
docs/LAB0.md            the first lab sheet
docs/AI_LOG_TEMPLATE.md the AI usage log you submit with every project
```

`docs/` holds the specification of each project from the moment that project begins (and,
for a team project, its templates): a fresh clone for P2 has the P1 and P2 specifications, one
for P3 has all three. This file is the same in every copy.

## The three build presets

| Preset | What it is for |
|---|---|
| `debug` | **Use this for everything.** Full warnings, debug symbols, AddressSanitizer and UndefinedBehaviorSanitizer switched on. Slower to run, but it catches memory bugs the moment they happen instead of three hours later. |
| `strict` | What grading checks. Same as `debug` but every warning is an error. Run it yourself before you push: the course's checker builds this preset, and a warning there shows up as a ✗ next to your commit. |
| `release` | Optimised, no sanitizers. Only for measuring speed. |

Switch between them with the CMake Tools status bar at the bottom of VS Code,
or by naming the preset on the command line.

## Adding your own files

1. Create `src/minesweeper.h` and `src/minesweeper.cpp`.
2. Add `src/minesweeper.cpp` to `COURSE_CORE_SOURCES` in `CMakeLists.txt`.
3. Create `tests/test_minesweeper.cpp` and add
   `course_add_test(test_minesweeper)` to `tests/CMakeLists.txt`.
4. Reconfigure (`cmake --preset debug`) and build.

## Reading a sanitizer report

When your program does something illegal with memory, it stops immediately and
prints a report. Read it from the top:

```
==12345==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x...
WRITE of size 1 at 0x... thread T0
    #0 0x... in main src/main.cpp:97          <-- YOUR line. Start here.
    #1 0x... in __libc_start_main
0x... is located 0 bytes to the right of 384-byte region
```

Three things to extract every time:

- **the error type** — `heap-buffer-overflow` (ran off the end of a `new[]`
  block), `heap-use-after-free` (used a pointer after `delete`),
  `attempting double-free`, `detected memory leaks` (forgot `delete[]`).
- **the first line naming one of your files** — that is where to look.
- **the last line** — it tells you *which* allocation you damaged and by how
  much. "0 bytes to the right of a 384-byte region" means you wrote at index
  384 of a 384-element array.

## The AI rules

This course's AI assistant is **Cline** (VS Code extension) backed by
**DeepSeek**, using your own API key — BYOK, no shared account. See
`docs/SETUP_WSL2.md` step 7 to install and configure it, but do not use it
until your course's staged AI policy says you can (weeks 1–3 are AI-off).

Coding assistants default to modern C++: `std::vector`, `std::unique_ptr`,
`<algorithm>`. All of that is banned this semester, because the point of the
course is to learn what those things are doing for you before you let them.

`AI_RULES.md` states the allowed subset, and is copied into `CLAUDE.md`,
`AGENTS.md`, `.github/copilot-instructions.md`, `.continue/rules/`, and
`.clinerules` so that whichever assistant you use picks it up automatically.
Do not delete those files. If you edit `AI_RULES.md`, run
`./scripts/sync_ai_rules.sh`.

**If your assistant is Cline:** it reads `.clinerules`, not `AGENTS.md`
directly — `AGENTS.md` is a convention some *other* tools read on their own.
Don't assume the rules are loaded just because `AGENTS.md` exists; see
`docs/SETUP_WSL2.md` step 7 for how to actually verify Cline is applying them.

Because DeepSeek is billed to your own key, there is no shared usage log for
grading — your `AI_LOG.md` is the only record of the key prompts you gave the
assistant and the responses you got back, and of what you did with them. Keep
it current.

### Telling Cline what week it is

Cline has no calendar — it cannot tell weeks 1–3 (AI off) from weeks 11–16
(full agent) unless you say so. **The first message in any new Cline
conversation must state the current week**, for example:

> It's week 5. What phase does that put us in?

Cline will read `AI_RULES.md`'s staged policy and tell you what it can and
can't do this week. If you skip this and just start asking questions, Cline
is instructed to ask you which phase applies before doing anything — but
don't rely on that prompt catching every case. State the week yourself, every
new conversation, before you ask anything else.

Submitting code that uses banned constructs is a correctness failure, not a
style failure, regardless of who or what wrote it.

## Before you submit, every time

```bash
cmake --preset strict
cmake --build --preset strict    # no warnings allowed
ctest --preset strict            # all tests pass, no leaks
git push                         # submission = your latest push to Gitea
```

The course has a checker (see "The course checker" below). It is not something you
run, and you need to know nothing about how it works. A green `strict` build on your own
machine *before* you push is still your job. New to git? Read `docs/GIT_BASICS.md` first — `git push` is
meaningless if you don't know what a commit is yet.

Plus: a completed `AI_LOG.md` (from the first project on), and be able to explain
any line of your own code.

## The course checker

Your TA runs the course's checker on your repository: at least at each project's deadline,
and sometimes earlier. You do not install it, configure it, or run it, and you do not need to
know how it works. It looks at your latest push, and a ✓ or ✗ with a short message appears
next to the commit it checked on Gitea.

What it does, in order:

1. Builds your project with the `strict` preset (warnings are errors).
2. Runs your own tests.
3. Runs the course's own tests against the functions the project spec names, and plays the
   game with a script of key presses.

(Only for projects whose functions the spec names. A project whose design is yours has no course
tests that link against your code; the checker then builds, runs your tests, plays your game and
reads your source and documents. The specification of each project says what the checker does for it.)

What you will see, for example:

| Next to your commit | What it means |
|---|---|
| ✓ build clean, all checks pass | Nothing to do. |
| ✓ build clean, all checks pass · 2 of 3 extra checks missed | Everything required passes. A few extra checks did not; the project's spec says what they look for. |
| ✗ build failed: main.cpp:42: unused variable 'x' | The `strict` build failed. Run `cmake --preset strict && cmake --build --preset strict` yourself and fix what it prints. |
| ✗ missing file(s): src/main.cpp | A file the spec requires is not in the commit you pushed. `git status`, then `git add`, commit and push. |
| ✗ the course's checks do not fit your code: … | A function name or signature differs from the spec. Compare yours with the table of required functions, letter by letter. |
| ✗ your own tests fail: test_grid | Run `ctest --preset strict` yourself and read the failing test. |
| ✗ 2 checks failed; first: a_flagged_cell_is_not_revealed | One of the course's checks failed. The sentence names what went wrong; reread that part of the spec. |
| ✗ memory error in a course check (…): heap-buffer-overflow | A sanitizer reported a memory bug while the course's checks ran. Run your own tests in the `debug` preset: the same report appears with line numbers. |
| ✗ playing the game with keys (…): … | The checker played your game with a script of key presses and it crashed, hung, left a sanitizer report or wrote a broken score file. Play the same way yourself in the `debug` preset. |
| checking… | The checker is running on this commit. |
| ✗ the checker could not finish; tell your TA | Something on the checker's side went wrong. It is not your code. |
| (nothing) | The checker has not been run on this commit yet. That is normal. |

It is a safety net, not your grade: your TA and your instructor grade your project. The checker
never changes your files, and it only ever reads what you
pushed, so a missing `git add` shows up as a ✗ there, not on your machine.
