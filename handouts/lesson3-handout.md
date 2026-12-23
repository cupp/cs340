# Concurrent Processing Lesson 3 handout: File descriptors, pipes, and signals

Work with a partner on paper. Talk through each step before you write it down.

## Warm-up (on your own, 3 minutes)

The shell runs `wc -l < notes.txt > count.txt`. Which process opens `count.txt`, and when? Does `wc` know its output is going to a file?

______________________________________________

## Part A: Descriptors and pipes (pairs)

1. A process starts with descriptors 0, 1, and 2 open, and runs the code below. `dup` returns the lowest free descriptor, like `open`.

```c
close(0);
int a = open("in.txt", O_RDONLY);
int b = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
int c = dup(1);
close(b);
int d = open("in.txt", O_RDONLY);
```

   a = ____   b = ____   c = ____   d = ____

2. What does `log.txt` contain afterward in each version?

```c
/* version 1 */
int fd = open("log.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
if (fork() == 0) {
    write(fd, "child\n", 6);
    exit(0);
}
wait(NULL);
write(fd, "parent\n", 7);
```

```c
/* version 2: start with log.txt missing */
int rc = fork();
int fd = open("log.txt", O_WRONLY | O_CREAT, 0644);
if (rc == 0) {
    write(fd, "child\n", 6);
    exit(0);
}
wait(NULL);
write(fd, "parent\n", 7);
```

| | Contents of `log.txt` | Why |
|---|---|---|
| Version 1 | | |
| Version 2 | | |

3. This program runs `ls | wc -l`. Write the `close` calls each process needs where the comments are.

```c
int fd[2];
pipe(fd);
if (fork() == 0) {              /* ls */
    dup2(fd[1], 1);
    /* closes? */
    execlp("ls", "ls", NULL);
    exit(127);
}
if (fork() == 0) {              /* wc -l */
    dup2(fd[0], 0);
    /* closes? */
    execlp("wc", "wc", "-l", NULL);
    exit(127);
}
/* closes? */
wait(NULL);
wait(NULL);
```

   What happens if the **parent** leaves out its `close(fd[1])`?

## Part B: Signals (pairs)

1. Which signal does each event send? Circle the one that no program can catch.

| Event | Signal |
|---|---|
| You press Ctrl-C | |
| You press Ctrl-Z | |
| `kill 4242` | |
| `kill -9 4242` | |
| A child process exits | |
| A write to a pipe whose read end is closed | |
| Dereferencing a null pointer | |

2. This program is running in the background as PID 4242.

```c
volatile sig_atomic_t stop = 0;

void on_int(int sig) {
    stop = 1;
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = on_int;
    sigaction(SIGINT, &sa, NULL);

    int n = 0;
    while (!stop) {
        n++;
        sleep(1);
    }
    printf("stopped after %d naps\n", n);
    return 0;
}
```

   2.5 seconds after it starts, you run one of these commands. What happens, and what exit status does the shell report? (A process killed by signal N gets status 128 + N; `SIGKILL` is 9 and `SIGTERM` is 15.)

| Command | What happens | Exit status |
|---|---|---|
| (a) `kill -INT 4242` | | |
| (b) `kill 4242` | | |
| (c) `kill -9 4242` | | |

3. A student changes the handler to `printf("caught it\n"); stop = 1;`. It works every time they test it. Why is it still wrong?

## Exit ticket

1. In `ls | wc -l`, the parent shell forgets to close its copy of the pipe's write end. What happens, and why?
2. What was least clear today?
