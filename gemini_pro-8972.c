//GEMINI-pro DATASET v1.0 Category: System administration ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return EXIT_FAILURE;
    }

    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", argv[1]);
        close(fd);
        return EXIT_FAILURE;
    }

    char *buf = malloc(st.st_size);
    if (buf == NULL) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    if (read(fd, buf, st.st_size) != st.st_size) {
        perror("read");
        free(buf);
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    // Do something with the file contents...

    free(buf);

    return EXIT_SUCCESS;
}