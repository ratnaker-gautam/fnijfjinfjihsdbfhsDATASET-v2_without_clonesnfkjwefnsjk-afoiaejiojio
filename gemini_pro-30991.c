//GEMINI-pro DATASET v1.0 Category: System administration ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the source file for reading
    int source_fd = open(argv[1], O_RDONLY);
    if (source_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Open the destination file for writing
    int destination_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (destination_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Allocate a buffer for reading data from the source file
    char buffer[BUFSIZ];

    // Read data from the source file and write it to the destination file until the end of the source file is reached
    ssize_t bytes_read;
    while ((bytes_read = read(source_fd, buffer, BUFSIZ)) > 0) {
        if (write(destination_fd, buffer, bytes_read) == -1) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    // Check for errors while reading from the source file
    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the source and destination files
    if (close(source_fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }
    if (close(destination_fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}