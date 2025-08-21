//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    int fd, n, i;
    char buf[1024];
    struct stat statbuf;

    fd = open("/proc", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    if (fstat(fd, &statbuf) == -1) {
        perror("fstat");
        exit(1);
    }

    if (!S_ISDIR(statbuf.st_mode)) {
        fprintf(stderr, "/proc is not a directory\n");
        exit(1);
    }

    while ((n = readdir(fd, buf)) > 0) {
        if (buf[0] < '0' || buf[0] > '9') {
            continue;
        }

        printf("%s", buf);

        close(fd);

        fd = openat(fd, buf, O_RDONLY);
        if (fd == -1) {
            perror("openat");
            exit(1);
        }

        if (fstat(fd, &statbuf) == -1) {
            perror("fstat");
            exit(1);
        }

        if (!S_ISDIR(statbuf.st_mode)) {
            fprintf(stderr, "%s is not a directory\n", buf);
            exit(1);
        }

        while ((n = readdir(fd, buf)) > 0) {
            if (strcmp(buf, ".") == 0 || strcmp(buf, "..") == 0) {
                continue;
            }

            printf("\t%s", buf);
        }

        close(fd);

        fd = open("/proc", O_RDONLY);
        if (fd == -1) {
            perror("open");
            exit(1);
        }
    }

    close(fd);

    return 0;
}