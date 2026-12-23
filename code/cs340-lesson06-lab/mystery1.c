/* Lesson 6, Part C. Don't read this file until you have solved it. */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    char buf[200];
    int fd = open("conf/settings.txt", O_RDONLY);
    ssize_t n = read(fd, buf, sizeof buf);
    if (n <= 0) {
        printf("cannot start\n");
        return 1;
    }
    printf("started with: ");
    fflush(stdout);
    write(1, buf, n);
    return 0;
}
