# Lab 0 — prove your toolchain works

**Time:** one lab session. **Weight:** pass/fail, but you cannot submit
Project 1 until this is passed.

You will not write any interesting code today. The point is that from next week
onwards, nobody in this room loses an hour to a broken compiler.

## What to hand in

A single PDF or markdown file with four screenshots and two short answers.

### 1. A green build

Run, in the VS Code terminal:

```bash
cmake --preset debug
cmake --build --preset debug
```

Screenshot the last few lines showing it linked `game` with no errors.

### 2. All tests passing

```bash
ctest --preset debug
```

Screenshot the summary line showing all tests passed.

### 3. The debugger stopped at a breakpoint

Open `src/main.cpp`, find the line marked `<<< BREAKPOINT HERE`, and click in
the gutter to the left of the line number to place a red dot. Press `F5`.
Press an arrow key in the terminal. Execution stops.

Screenshot the whole VS Code window showing: the yellow highlighted line, the
**Variables** panel, and the **Call Stack** panel.

**Answer in one sentence:** what value does `key` hold, and why is it that
number and not the number of the letter you pressed?

### 4. A sanitizer report you caused on purpose

In `src/main.cpp`, find the `DELIBERATE BUG` block and uncomment the first line:

```cpp
room.data()[room.cell_count()] = 'X';   // writing one past the end
```

Rebuild and run. The program will stop with a long red report.

Screenshot the first fifteen lines of it.

**Answer in two or three sentences:** the report names an error type, a source
file and a line number. Which line does it blame, and how far past the end of
the array did the write go? Then put the comment back.

## Check you are ready

Before you leave the lab, run this and make sure it passes — it is exactly
what the automatic grader will run on your submissions:

```bash
cmake --preset strict && cmake --build --preset strict && ctest --preset strict
```

This build treats every warning as an error. If it fails now, it will fail on
every project you submit.

## One more check — not graded

Confirm Cline is installed (`docs/SETUP_WSL2.md` step 7) and that you can see
a DeepSeek key in its settings panel. Do **not** send it a prompt today — AI
assistance is off for weeks 1–3 by course policy. Installing it now just means
it is ready when that changes in week 4.
