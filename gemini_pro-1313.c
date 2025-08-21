//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

int main(int argc, char **argv) {
    int fd;
    char *buf;
    size_t len;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    len = lseek(fd, 0, SEEK_END);
    if (len < 0) {
        perror("lseek");
        close(fd);
        exit(EXIT_FAILURE);
    }

    buf = malloc(len);
    if (buf == NULL) {
        perror("malloc");
        close(fd);
        exit(EXIT_FAILURE);
    }

    lseek(fd, 0, SEEK_SET);
    if (read(fd, buf, len) < 0) {
        perror("read");
        free(buf);
        close(fd);
        exit(EXIT_FAILURE);
    }

    close(fd);

    // Do something with the data in buf

    free(buf);

    return EXIT_SUCCESS;
}