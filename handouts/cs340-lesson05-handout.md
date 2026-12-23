# Concurrent Processing Lesson 5 handout: Context switches and timer interrupts

Reading: OSTEP 6, from 6.3 to the end. Work with a partner on paper. Talk through each step before you write it down.

## Warm-up (on your own, 3 minutes)

A machine has one CPU, and someone runs a program whose `main` is just `while (1) { }`.

How many system calls does the loop make? ____ From what you know so far, when does the OS get to run again?

______________________________

## Words for today

- **Timer interrupt:** a device interrupts the CPU every few milliseconds, whatever is running.
- **User registers:** what the *program* was doing. **Kernel registers:** what the *kernel* was doing for that process.
- **`sepc`:** where the hardware puts the pc at a trap or interrupt. `sret` copies it back.
- **Process structure:** the kernel's record for one process (the PCB from Lesson 1).
- **`switch()`:** the kernel function that changes from one process to another.

As in Lesson 4, answer for RISC-V, not for OSTEP's machine.

## Part A: From one process to another (pairs)

1. The timer goes off while A is running, and the OS decides to run B, which was switched out earlier. Who does each step: the **hardware**, the **trap handler**, or **`switch()`**?

| Step | Who? | Where? |
|---|---|---|
| 1. Save A's pc | | to __________ |
| 2. Save A's user registers and `sepc` | | to __________ |
| 3. Save A's kernel registers | | to __________ |
| 4. Load B's kernel registers | | from __________ |
| 5. Load B's user registers and `sepc` | | from __________ |
| 6. Load B's pc | | from __________ |

2. Trace those steps on a small RISC-V machine whose only registers are the pc, `ra`, `sp` and `t0`, plus `sepc`.

   - `stvec` holds 9000. A's kernel stack pointer is 9300 once its registers are saved.
   - B's kernel stack holds `sepc` 212, `ra` 40, `sp` 600, `t0` 9.
   - B's process structure holds `ra` 9080, `sp` 9700.
   - `switch()` saves and loads only `ra` and `sp`, then executes `ret`.

   Fill in the empty boxes. (KS is A's kernel stack: `sepc`, `ra`, `sp`, `t0`. PS is A's process structure: `ra`, `sp`.)

| After | pc | `sepc` | `ra`, `sp`, `t0` | KS | PS |
|---|---|---|---|---|---|
| A running | 104 | -- | 60, 800, 5 | -- | -- |
| step 1 | | | | -- | -- |
| step 2 | 9040 | | 60, 9300, 5 | | -- |
| `switch()` called | 9500 | 104 | 9080, 9300, 7 | | -- |
| step 3 | 9500 | 104 | 9080, 9300, 7 | | |
| step 4 | | | | | |
| step 5 | 9160 | | | | |
| step 6 | | | | | |

   (a) The `ra` in A's process structure equals the one in B's. Why?

   (b) Step 5 overwrites `sepc`, which held A's pc. Why isn't A's pc lost?

3. What could go wrong in each case?

   (a) The trap handler forgets to save `t0`.

   (b) Any program may turn off the timer.

## Part B: What switching costs (pairs)

1. A context switch costs $s = 5$ microseconds, and each process runs for a time slice $T$ before the next switch. The overhead is $\frac{s}{T+s}$.

   (a) Overhead with $T = 10$ ms: ________   With $T = 100$ microseconds: ________

   (b) What is the shortest slice that keeps the overhead to 1% or less? ________

   (c) With 20 ready processes and $T = 10$ ms, about how long does a process wait between its turns? ________

2. Two copies of program X shared one CPU for 2 seconds. Then two copies of program Y shared it. Linux reported these context switches for *each copy*:

| Program | Voluntary | Involuntary |
|---|---|---|
| X | 0 | 250 |
| Y | 1000 | 0 |

   One program computes without stopping; the other sleeps for 1 ms, 1000 times. Which is which, and how do you know? About how long is a time slice on this machine?

3. Two processes on one CPU bounce a byte back and forth through two pipes. Measured on a Linux machine:

   - one round trip: 1620 ns
   - one `write` and one `read` on a pipe in a single process, with no switch: 242 ns

   (a) In one round trip, how many context switches are there? ____ How many `write` and `read` pairs? ____

   (b) Estimate the cost of one context switch. ________

   (c) Why must both processes be on the same CPU?

## Exit ticket

1. The timer goes off while A is running, and the OS switches to B. The OS saves A's registers in two places. Name both, and say which part of the OS does each save.
2. What was least clear today?
