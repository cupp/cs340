# Concurrent Processing Lesson 1 handout: The process abstraction

Work with a partner on paper. Talk through each step before you write it down.

## Warm-up (on your own, 3 minutes)

Guess: how many programs are running on your laptop right now? ________ How many CPU cores does it have? ________

## Part A: What a process is (pairs)

1. While this program runs, where is each item: **code**, **static data**, **heap**, **stack**, or a **register**?

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int visits = 0;                          /* (a) */

void greet(const char *who) {            /* (b) the code of greet */
    visits++;
    printf("hello, %s\n", who);          /* (c) the string "hello, %s\n" */
}

int main(int argc, char *argv[]) {       /* (d) the strings in argv */
    char *name = malloc(16);             /* (e) the pointer name, (f) the 16 bytes */
    strcpy(name, "Ada");
    greet(name);                         /* (g) which instruction runs next */
    free(name);
    return 0;
}
```

| Item | Where it lives |
|---|---|
| (a) `visits` | |
| (b) the code of `greet` | |
| (c) the string `"hello, %s\n"` | |
| (d) the strings in `argv` | |
| (e) the pointer `name` | |
| (f) the 16 bytes from `malloc` | |
| (g) which instruction runs next | |

2. Put the OS's steps for starting a program in order: ____ ____ ____ ____

   (a) set up standard input, output, and error
   (b) jump to `main`
   (c) load the code and static data from the executable
   (d) allocate the stack and place `argc` and `argv` on it

3. Two students on the same machine run this same program at the same time. How many processes are there? ____ How many copies of the program are on disk? ____ If one process increments `visits`, does the other see it? Why?

## Part B: Process states (pairs)

Conventions (the same as OSTEP's `process-run.py`):

- Each instruction takes one tick. `cpu` uses the CPU for one tick.
- An `io` instruction takes one tick to issue. Then the process is `BLOCKED` for 3 ticks. Then it must run one more tick, `io_done`, before its next instruction.
- The OS switches to another process when the running one issues I/O. A process whose I/O finishes waits as `READY` until the running process ends or blocks.

The two processes:

- Process A: `cpu`, `io`, `cpu`
- Process B: `cpu`, `cpu`, `cpu`, `cpu`

Write each process's state at each tick: `RUN:cpu`, `RUN:io`, `RUN:io_done`, `BLOCKED`, `READY`, or `DONE`.

1. **A starts first.**

| Tick | A | B |
|---|---|---|
| 1 | | |
| 2 | | |
| 3 | | |
| 4 | | |
| 5 | | |
| 6 | | |
| 7 | | |
| 8 | | |

   Everything finishes at tick ____. The CPU was busy for ____ ticks.

2. **B starts first.**

| Tick | A | B |
|---|---|---|
| 1 | | |
| 2 | | |
| 3 | | |
| 4 | | |
| 5 | | |
| 6 | | |
| 7 | | |
| 8 | | |
| 9 | | |
| 10 | | |
| 11 | | |

   Everything finishes at tick ____. The CPU was busy for ____ ticks.

3. Which order is better? What's the general rule?

## Exit ticket

1. A running process starts a read from disk. What state does it move to? When the read completes, what state does it move to next, and why not straight back to running?
2. What was least clear today?
