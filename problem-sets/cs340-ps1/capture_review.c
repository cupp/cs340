/* CProc Problem Set 1, Problem 7: six versions of capture().
 *
 * An assistant was asked for the function below and wrote six versions.
 *
 *     ssize_t capture(char *const argv[], char *buf, size_t size, int *status)
 *
 *     Run the command argv (ending with NULL) and wait for it to end. Put
 *     everything it writes to standard output into buf, and return the number
 *     of bytes. Store in *status its exit status, or 128 + N if signal N
 *     killed it, or 127 if the command couldn't be run. Return -1 if pipe()
 *     or fork() fails.
 *
 * The full specification is in the problem set. Build with make, then:
 *     ./capture_review          run the example test on all six versions
 *     ./capture_review c        run it on version c only
 * Each version runs in its own process with a time limit of LIMIT seconds, so
 * a version that hangs can't stop the others. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define LIMIT 10

typedef ssize_t capture_fn(char *const argv[], char *buf, size_t size,
                           int *status);

/* Given, and correct: turn waitpid()'s value into a shell's exit status. */
static int shell_status(int ws) {
    return WIFSIGNALED(ws) ? 128 + WTERMSIG(ws) : WEXITSTATUS(ws);
}

static ssize_t capture_a(char *const argv[], char *buf, size_t size,
                         int *status) {
    int fd[2], ws;
    if (pipe(fd) < 0)
        return -1;
    pid_t pid = fork();
    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    if (pid == 0) {
        dup2(fd[1], 1);
        close(fd[0]);
        close(fd[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(fd[1]);
    /* let the command finish, so that all of its output is ready */
    waitpid(pid, &ws, 0);
    *status = shell_status(ws);
    size_t total = 0;
    ssize_t n;
    while ((n = read(fd[0], buf + total, size - total)) > 0)
        total += n;
    close(fd[0]);
    return total;
}

static ssize_t capture_b(char *const argv[], char *buf, size_t size,
                         int *status) {
    int fd[2], ws;
    if (pipe(fd) < 0)
        return -1;
    pid_t pid = fork();
    if (pid == 0) {
        close(1);
        if (dup(fd[1]) != 1)
            _exit(127);
        close(fd[1]);
        close(fd[0]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(fd[1]);
    if (pid < 0) {
        close(fd[0]);
        return -1;
    }
    char *next = buf;
    for (;;) {
        ssize_t n = read(fd[0], next, buf + size - next);
        if (n <= 0)
            break;
        next += n;
    }
    close(fd[0]);
    waitpid(pid, &ws, 0);
    *status = shell_status(ws);
    return next - buf;
}

static ssize_t capture_c(char *const argv[], char *buf, size_t size,
                         int *status) {
    int fd[2], ws;
    if (pipe(fd) < 0)
        return -1;
    pid_t pid = fork();
    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    if (pid == 0) {
        dup2(fd[1], 1);
        close(fd[0]);
        close(fd[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(fd[1]);
    /* buf has room for everything, so ask for it all at once */
    ssize_t n = read(fd[0], buf, size);
    close(fd[0]);
    waitpid(pid, &ws, 0);
    *status = shell_status(ws);
    return n;
}

static ssize_t capture_d(char *const argv[], char *buf, size_t size,
                         int *status) {
    int fd[2], ws;
    if (pipe(fd) < 0)
        return -1;
    pid_t pid = fork();
    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    if (pid == 0) {
        dup2(fd[1], 1);
        close(fd[0]);
        close(fd[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(fd[1]);
    size_t total = 0;
    while (total < size && read(fd[0], buf + total, 1) == 1)
        total++;
    close(fd[0]);
    waitpid(pid, &ws, 0);
    *status = shell_status(ws);
    return total;
}

static ssize_t capture_e(char *const argv[], char *buf, size_t size,
                         int *status) {
    int fd[2], ws;
    if (pipe(fd) < 0)
        return -1;
    pid_t pid = fork();
    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    if (pid == 0) {
        dup2(fd[1], 1);
        close(fd[0]);
        close(fd[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(fd[1]);
    size_t total = 0;
    ssize_t n;
    while ((n = read(fd[0], buf + total, size - total)) > 0)
        total += n;
    waitpid(pid, &ws, 0);
    *status = shell_status(ws);
    return total;
}

static ssize_t capture_f(char *const argv[], char *buf, size_t size,
                         int *status) {
    int fd[2], ws;
    if (pipe(fd) < 0)
        return -1;
    pid_t pid = fork();
    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    if (pid == 0) {
        dup2(fd[1], 1);
        close(fd[0]);
        close(fd[1]);
        execvp(argv[0], argv);
        /* only reached if the command couldn't be run */
        exit(127);
    }
    close(fd[1]);
    size_t total = 0;
    ssize_t n;
    while ((n = read(fd[0], buf + total, size - total)) > 0)
        total += n;
    close(fd[0]);
    waitpid(pid, &ws, 0);
    *status = shell_status(ws);
    return total;
}

static capture_fn *const versions[] = {capture_a, capture_b, capture_c,
                                       capture_d, capture_e, capture_f};

/* The example test. Return 1 if version capture passes, and 0 if not. */
static int example_test(capture_fn *capture) {
    char buf[100];
    int status = -1;
    char *hello[] = {"echo", "hello", NULL};
    ssize_t n = capture(hello, buf, sizeof buf, &status);
    if (n != 6 || memcmp(buf, "hello\n", 6) != 0 || status != 0)
        return 0;
    char *fails[] = {"false", NULL};
    n = capture(fails, buf, sizeof buf, &status);
    return n == 0 && status == 1;
}

/* Add your own tests here, and call them from run_tests(). */

static int run_tests(capture_fn *capture) {
    return example_test(capture);
}

int main(int argc, char *argv[]) {
    for (int v = 0; v < 6; v++) {
        char letter = 'a' + v;
        if (argc > 1 && argv[1][0] != letter)
            continue;
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        if (pid == 0) {
            alarm(LIMIT);                   /* SIGALRM ends a hung version */
            _exit(run_tests(versions[v]) ? 0 : 1);
        }
        int ws;
        waitpid(pid, &ws, 0);
        if (WIFSIGNALED(ws) && WTERMSIG(ws) == SIGALRM)
            printf("%c: no answer after %d seconds\n", letter, LIMIT);
        else
            printf("%c: %s\n", letter,
                   shell_status(ws) == 0 ? "passed" : "FAILED");
    }
    return 0;
}
