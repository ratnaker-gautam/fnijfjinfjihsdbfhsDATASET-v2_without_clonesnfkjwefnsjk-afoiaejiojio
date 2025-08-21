//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *filename = argv[1];

    struct stat fileinfo;
    if (stat(filename, &fileinfo) == -1) {
        perror("stat");
        return EXIT_FAILURE;
    }

    if (!S_ISREG(fileinfo.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", filename);
        return EXIT_FAILURE;
    }

    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    char *buffer = malloc(fileinfo.st_size);
    if (buffer == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    if (read(fd, buffer, fileinfo.st_size) == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    close(fd);

    // Perform data recovery ...

    printf("Recovered data: %s\n", buffer);

    free(buffer);

    return EXIT_SUCCESS;
}