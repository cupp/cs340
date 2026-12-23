/* Lesson 6, Part C. Don't read this file until you have solved it. */
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    int to_child[2], to_parent[2];
    char buf[100];
    if (pipe(to_child) < 0 || pipe(to_parent) < 0) {
        perror("pipe");
        exit(1);
    }
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        close(to_child[1]);
        close(to_parent[0]);
        read(to_child[0], buf, sizeof buf);     /* wait for a question */
        write(to_parent[1], "42\n", 3);
        exit(0);
    }
    close(to_child[0]);
    close(to_parent[1]);
    ssize_t n = read(to_parent[0], buf, sizeof buf);
    write(to_child[1], "what is 6 x 7?\n", 15);
    printf("the answer: %.*s", (int) n, buf);
    wait(NULL);
    return 0;
}
