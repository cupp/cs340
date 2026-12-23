# Concurrent Processing Lesson 6 handout: Tool lab: gdb, make and strace

**Problem Set 1 is due today.**

Work with a partner at one computer. One of you types and the other reads the handout and writes the answers. **Swap at Part B.** You need Linux, with `gcc`, `make`, `gdb` and `strace`.

Copy the folder `cs340-lesson06-lab`, go into it, and run `make`. Don't open `mystery1.c` or `mystery2.c` until you have solved them.

## Which tool?

| Question | Tool |
|---|---|
| What was my program doing when it crashed? Who changed this variable? | `gdb` |
| Why didn't my change do anything? | `make` |
| What is my program asking the kernel for? What is it waiting for? | `strace` |

## Part A: gdb (pairs, 14 minutes)

| Command | What it does |
|---|---|
| `gdb --args ./tally FILE` | start gdb on a program and its arguments |
| `run` | run it, until it ends, crashes or reaches a breakpoint |
| `bt` | show the stack: who called whom (a *backtrace*) |
| `frame 2` | look at frame number 2 of the backtrace |
| `print x` | show a variable of that frame, or an expression such as `t->used` |
| `break main` | stop whenever `main` is called |
| `next`, `step` | run one line; `step` goes into functions |
| `watch x` | stop whenever the value of `x` changes |
| `continue` | run on, to the next stop |
| `quit` | leave |

`tally FILE` counts how often each word appears in a file.

1. **A crash.** Run `./tally txet.txt` (yes, misspelled). Then run it in gdb.

   (a) Which function did it crash in? Is it one of ours? ______________________

   (b) Which line of `tally.c` was running? ____ Go to the frame of `main`, and print `in` and `argv[1]`. What are they?

   ______________________

   (c) What is the mistake in `main`? You don't have to fix it now.

   ______________________

2. **A wrong answer.** Run `./tally text.txt`. Compare the output with the file.

   (a) Which line of the output is wrong, and how? ______________________

   (b) That word is `table.entries[7]`. Find out who changes its count: in gdb, stop at `main`, `watch table.entries[7].count`, and `continue`. At each stop, write the new value, the line, and what the code there is trying to do.

| Stop | New value | Line | What the code is trying to do |
|---|---|---|---|
| 1st | | | |
| 2nd | | | |

   (c) At the first stop, print `i`, and look at `struct entry` in `words.h`. What happened?

   ______________________

   (d) How many bytes does this word need in memory? ____

## Part B: make (swap roles, 9 minutes)

A **rule** in a Makefile says what a file is made from. `make` runs the command if the **target** is missing or is older than one of its **prerequisites**.

```
target: prerequisites
	command
```

1. In `words.h`, change `WORD_SIZE` from 16 to 32. Run `make`, and then `./tally text.txt`. What happened, and why?

   ______________________

2. Someone suggests `touch words.c`, which marks it as changed. Do it, run `make`, and run `./tally text.txt` again. Which files were compiled this time? ______________________

   Why is the output so strange? (What does each `.o` file believe about `struct entry`?)

   ______________________

3. Read the rules in the Makefile and find what is missing. Fix it by adding **one line**, and check that `./tally text.txt` is right.

   ______________________

4. With your fix, which commands does `make` run after each change? Predict, then check with `touch FILE` and `make`.

| Changed file | Compiles `tally.c`? | Compiles `words.c`? | Links `tally`? |
|---|---|---|---|
| `words.c` | | | |
| `words.h` | | | |
| `text.txt` | | | |

## Part C: strace (9 minutes)

| Command | What it does |
|---|---|
| `strace ./prog` | show every system call, with its arguments and result |
| `strace -e trace=openat,read ./prog` | show only these |
| `strace -f ./prog` | follow the children too |
| `strace -f -y ./prog` | also show what each descriptor refers to |

1. `./mystery1` prints `cannot start`. **Without looking at its source or changing it**, make it start. Which system call showed you the problem? ______________________

2. `./mystery2` never ends. Press Ctrl-C, and run it again under `strace -f`.

   (a) How many processes are there? What is each one waiting for?

   ______________________

   (b) Why will neither ever continue? What rule about who goes first would prevent this?

   ______________________

## Exit ticket

1. Which tool would you try first, and what would you look for?

   (a) Your server stops answering but is still running.

   (b) Your server crashes on the third request.

   (c) You fixed a bug, but the program behaves as it did before.

2. What was least clear today?
