//GEMINI-pro DATASET v1.0 Category: System administration ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat statbuf;
    if (fstat(fd, &statbuf) == -1) {
        perror("fstat");
        close(fd);
        return EXIT_FAILURE;
    }

    if (!S_ISREG(statbuf.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", argv[1]);
        close(fd);
        return EXIT_FAILURE;
    }

    char *buffer = malloc(statbuf.st_size);
    if (buffer == NULL) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    if (read(fd, buffer, statbuf.st_size) != statbuf.st_size) {
        perror("read");
        free(buffer);
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    int i;
    int count = 0;
    for (i = 0; i < statbuf.st_size; i++) {
        if (buffer[i] == '\n') {
            count++;
        }
    }

    printf("The file %s has %d lines\n", argv[1], count);

    free(buffer);

    return EXIT_SUCCESS;
}