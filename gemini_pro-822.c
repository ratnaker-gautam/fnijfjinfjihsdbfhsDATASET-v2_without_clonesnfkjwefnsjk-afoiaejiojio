//GEMINI-pro DATASET v1.0 Category: System administration ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source-file> <destination-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the source file for reading.
    int source_fd = open(argv[1], O_RDONLY);
    if (source_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Get the size of the source file.
    struct stat statbuf;
    if (fstat(source_fd, &statbuf) == -1) {
        perror("fstat");
        close(source_fd);
        return EXIT_FAILURE;
    }

    // Allocate a buffer to hold the file contents.
    char *buffer = malloc(statbuf.st_size);
    if (buffer == NULL) {
        perror("malloc");
        close(source_fd);
        return EXIT_FAILURE;
    }

    // Read the file contents into the buffer.
    if (read(source_fd, buffer, statbuf.st_size) != statbuf.st_size) {
        perror("read");
        free(buffer);
        close(source_fd);
        return EXIT_FAILURE;
    }

    // Close the source file.
    close(source_fd);

    // Open the destination file for writing.
    int destination_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (destination_fd == -1) {
        perror("open");
        free(buffer);
        return EXIT_FAILURE;
    }

    // Write the file contents to the destination file.
    if (write(destination_fd, buffer, statbuf.st_size) != statbuf.st_size) {
        perror("write");
        free(buffer);
        close(destination_fd);
        return EXIT_FAILURE;
    }

    // Close the destination file.
    close(destination_fd);

    // Free the buffer.
    free(buffer);

    return EXIT_SUCCESS;
}