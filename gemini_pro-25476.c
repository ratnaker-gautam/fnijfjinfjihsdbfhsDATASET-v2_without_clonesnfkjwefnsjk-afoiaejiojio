//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 4096

// paranoid file synchronizer

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s src dst\n", argv[0]);
        exit(1);
    }

    int srcfd, dstfd;
    if ((srcfd = open(argv[1], O_RDONLY)) == -1) {
        perror("open");
        exit(1);
    }

    if ((dstfd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1) {
        perror("open");
        exit(1);
    }

    char buf[BUFSIZE];
    ssize_t nread, nwritten;
    while ((nread = read(srcfd, buf, BUFSIZE)) > 0) {
        if ((nwritten = write(dstfd, buf, nread)) != nread) {
            perror("write");
            exit(1);
        }
    }

    if (nread == -1) {
        perror("read");
        exit(1);
    }

    if (close(srcfd) == -1) {
        perror("close");
        exit(1);
    }

    if (close(dstfd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}