# Concurrent Processing Lesson 2 handout: fork, exec, and wait

Work with a partner on paper. Talk through each step before you write it down. Assume each program runs in a terminal and every `fork()` succeeds.

## Warm-up (on your own, 3 minutes)

How many lines does this print? ________

```c
int main(void) { fork(); fork(); printf("hi\n"); return 0; }
```

## Part A: fork and wait (pairs)

1. What does this print?

```c
int x = 100;

int main(void) {
    int rc = fork();
    if (rc == 0) {
        x = x + 1;
        printf("child: x = %d\n", x);
    } else {
        wait(NULL);
        x = x - 1;
        printf("parent: x = %d\n", x);
    }
    printf("x = %d\n", x);
    return 0;
}
```

______________________________________________

______________________________________________

______________________________________________

______________________________________________

2. How many lines does this print? ____ How many say `i = 0`? ____ How many say `i = 1`? ____

```c
for (int i = 0; i < 2; i++) {
    fork();
    printf("i = %d\n", i);
}
```

3. Which of these outputs can this program produce? Circle the possible ones. (Each letter is on its own line; they're shown on one line to save space.)

```c
printf("A\n");
int rc = fork();
if (rc == 0)
    printf("B\n");
else
    printf("C\n");
printf("D\n");
```

   (a) `A B D C D`   (b) `A C D B D`   (c) `A B C D D`   (d) `A D B C D`   (e) `A B D D C`

   For each one you didn't circle, say why it's impossible.

## Part B: exec, exit status, and zombies (pairs)

1. What does this print? ________________ What if `"echo"` were misspelled `"ehco"`? ________________

```c
printf("before\n");
fflush(stdout);
char *args[] = {"echo", "hello", NULL};
execvp(args[0], args);
printf("after\n");
```

2. Fill in the blanks so this program runs `wc -l notes.txt` in a child and reports the child's exit status.

```c
char *args[] = {"wc", "-l", "notes.txt", NULL};
pid_t pid = ______;
if (pid < 0) {
    perror("fork");
    exit(1);
} else if (pid == 0) {
    ______(args[0], args);
    perror("execvp");
    ______;                          /* why is this line needed? */
}
int status;
______(pid, &status, 0);
if (WIFEXITED(status))
    printf("wc exited with status %d\n", ______(status));
```

   Why is the line after `perror("execvp")` needed?

   With a three-line `notes.txt`, what does it print?

   What if `notes.txt` doesn't exist?

3. A program forks a child that calls `exit(0)` immediately. The parent prints the child's PID and then sleeps for a minute without calling `wait()`. During that minute, `ps -o pid,ppid,stat,cmd` shows the child. What is its state? What happens to it when the parent finally exits?

## Exit ticket

1. Why are `fork()` and `exec()` separate calls instead of one "run this program" call?
2. What was least clear today?
