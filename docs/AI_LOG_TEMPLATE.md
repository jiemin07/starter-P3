# AI usage log — Project N

Every project submission must include a completed copy of this file. It is
worth marks. This file is a **log of the key prompts you gave to AI agents and
the responses you got back** — kept as you go, not rebuilt at the end. A log
that says "I asked it to write Minesweeper and it did" earns none of the marks.

**Student:**
**Project:**
**Assistant(s) and model(s) used:**
**Course AI phase in force:** (0 = off, 1 = explain only, 2 = pair programmer, 3 = full agent)

---

## 1. Key prompts and responses

One entry per key exchange, in the order they happened. "Key" means the
exchange changed what you understood or what you wrote — you do not need to
log every "thanks" or one-line follow-up. Copy the prompt exactly as you typed
it. Paste the response, or the part of it that matters (mark anything you cut
with `[...]`). Then say what you did with it.

Copy this block for each entry:

### Entry 1 — (date, and which file or function it was about)

**Prompt:**

```text
paste exactly what you asked the assistant
```

**Response:**

```text
paste what it answered (or the relevant part, with [...] where you cut)
```

**What I did with it:** (used it as it was / changed it — how / rejected it —
why)

---

## 2. Where the assistant was wrong

At least one entry is required. If the assistant genuinely never made a
mistake, you did not ask it anything hard enough. Point back to the entry
number in section 1 where the prompt and response are logged.

**Entry number in section 1:**

**What it produced:**

```cpp
// paste the wrong code
```

**What was wrong with it:**

**How I found out:** (compiler warning / sanitizer / test failure / read it and
noticed / it just looked wrong)

**What I replaced it with:**

## 3. Course-subset violations

The assistant will try to use `std::vector` and `std::unique_ptr`. Record each
time it did, and what you used instead. (The prompt and response are in
section 1; this table is the summary.)

| It suggested | Why that is banned in this course | What I wrote instead |
|---|---|---|
| | | |

## 4. Code I cannot fully explain

Be honest. There is no penalty for a short, specific entry here, and a large
penalty for a false "none": a log that claims the assistant never erred earns nothing.

## 5. Declaration

> I understand every line of the code I am submitting and can explain any part
> of it on request. The design decisions are mine.

**Signed:**
