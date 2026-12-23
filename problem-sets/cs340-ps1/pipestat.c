/* CProc Problem Set 1, Problem 6: pipestat
 *
 * ./pipestat LEFT [ARGS...] : RIGHT [ARGS...]
 *
 * Runs LEFT | RIGHT, then reports on standard error how each one ended.
 * Name: */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/* Print how the command called name ended, on standard error, as
 *     name: exited N            or
 *     name: killed by signal N
 * Return the status a shell would report: N, or 128 + N for a signal.
 * status is the value that waitpid() stored. */
int report(const char *name, int status) {
    /* Problem 6: your code here */
    (void) name;
    (void) status;
    return 1;
}

/* Run left | right, wait for both, and report on left and then on right.
 * Return the value of report() for right. Both arrays end with NULL. */
int run_pipeline(char *left[], char *right[]) {
    /* Problem 6: your code here */
    (void) left;
    (void) right;
    fprintf(stderr, "pipestat: not implemented\n");
    return 1;
}

/* Given: split the command line at the ":" and run the two commands. */
int main(int argc, char *argv[]) {
    int colon = 1;
    while (colon < argc && strcmp(argv[colon], ":") != 0)
        colon++;
    if (colon == 1 || colon >= argc - 1) {
        fprintf(stderr, "usage: pipestat LEFT [ARGS...] : RIGHT [ARGS...]\n");
        return 2;
    }
    argv[colon] = NULL;                     /* ends the left command */
    return run_pipeline(argv + 1, argv + colon + 1);
}
