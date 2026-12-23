# Concurrent Processing Lesson 4 handout: System calls and traps

Reading: OSTEP 6, through 6.2. Work with a partner on paper. Talk through each step before you write it down.

## Warm-up (on your own, 3 minutes)

A machine has one CPU. The OS starts this program by jumping to its `main`.

```c
int main(void) {
    long sum = 0;
    for (long i = 0; i < 1000000000; i++)
        sum += i;
    printf("%ld\n", sum);
    return 0;
}
```

While the loop is running, is the operating system running?

______________________________

## Words for today

- **User mode:** the CPU refuses privileged operations. **Kernel mode:** it allows everything.
- **`ecall`:** the instruction that enters the kernel (a *trap*). **`sret`:** the instruction that goes back.
- **`stvec`:** a control register holding the address of the kernel's trap handler. The OS sets it at boot.
- **`sepc`:** a control register holding the pc of the program that trapped.
- **Kernel stack:** one per process, in memory the program can't touch.

**If you have read OSTEP 6:** the book describes a different machine, whose hardware saves all the registers and has a table of handlers. Answer for RISC-V, as on the slides.

## Part A: Entering the kernel (pairs)

1. Can a program do this in user mode, or does it take kernel mode? Write **U** or **K**.

| Operation | U or K |
|---|---|
| (a) add two registers | |
| (b) store into a local variable | |
| (c) tell the disk to read a block | |
| (d) call `strlen()` | |
| (e) turn off interrupts | |
| (f) change the address in `stvec` | |
| (g) execute `ecall` | |
| (h) read another process's memory | |

2. A program calls `write(1, "hi\n", 3)`. Put these steps in order, and say who does each: the **library**, the **hardware**, or the **OS**.

   (a) copy the pc to `sepc`, switch to kernel mode, jump to the address in `stvec`

   (b) put the system-call number in `a7` and the arguments in `a0`, `a1` and `a2`

   (c) check the number and the arguments, and do the work

   (d) switch to user mode and copy `sepc` to the pc

   (e) execute `ecall`

   (f) reload the registers and `sepc` from the kernel stack, then execute `sret`

   (g) return the result to the caller

   (h) save the program's registers and `sepc` on the kernel stack

| | 1st | 2nd | 3rd | 4th | 5th | 6th | 7th | 8th |
|---|---|---|---|---|---|---|---|---|
| Step | | | | | | | | |
| Who | | | | | | | | |

3. An `ecall` comes with a system-call *number*, in `a7`. Suppose it came with the *address* in the kernel to jump to. How could a program use that to read a file it has no permission to read?

## Part B: Crossing the boundary (pairs)

1. How many `write` system calls does `strace` show for this program?

```c
for (int i = 1; i <= 3; i++)
    printf("line %d\n", i);
```

   `./lines` in a terminal: ____   `./lines > out.txt`: ____   Why?

2. Descriptors 0, 1 and 2 are open, and `kaddr` is an address in the kernel. What happens in each case: it returns -1 (with which `errno`, `EBADF` or `EFAULT`?), the process is killed, or it works?

| Code | What happens | Who notices? |
|---|---|---|
| `write(7, "hi\n", 3);` | | |
| `write(1, NULL, 3);` | | |
| `write(1, kaddr, 3);` | | |
| `char c = *(char *) NULL;` | | |

3. This loop copies a file of 1 MB (1,048,576 bytes).

```c
while ((n = read(in, buf, size)) > 0)
    write(out, buf, n);
```

   Count the system calls the loop makes. Then estimate the time, if each call takes about 150 ns.

| `size` | `read` calls | `write` calls | Total | Estimated time |
|---|---|---|---|---|
| 1 | | | | |
| 4096 | | | | |

## Exit ticket

1. A program calls `read()`. Name two things the hardware does at the `ecall`. Why does the program pass a system-call number and not the address of the kernel's code?
2. What was least clear today?
