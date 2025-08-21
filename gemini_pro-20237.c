//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFSIZE 4096

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int srcfd, dstfd;
    if ((srcfd = open(argv[1], O_RDONLY)) == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    if ((dstfd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    char buf[BUFSIZE];
    int n;
    while ((n = read(srcfd, buf, BUFSIZE)) > 0) {
        if (write(dstfd, buf, n) == -1) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    if (n == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    if (close(srcfd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }
    if (close(dstfd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}