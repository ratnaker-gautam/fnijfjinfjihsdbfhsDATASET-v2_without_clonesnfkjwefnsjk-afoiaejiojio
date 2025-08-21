//GEMINI-pro DATASET v1.0 Category: System administration ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Check if the user provided a file name.
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the file name from the command line.
    char *fileName = argv[1];

    // Open the file in read-only mode.
    int fd = open(fileName, O_RDONLY);
    if (fd == -1) {
        // Handle the error.
        perror("open");
        return EXIT_FAILURE;
    }

    // Get the size of the file.
    struct stat statbuf;
    if (fstat(fd, &statbuf) == -1) {
        // Handle the error.
        perror("fstat");
        close(fd);
        return EXIT_FAILURE;
    }

    // Allocate a buffer to hold the file contents.
    char *buffer = malloc(statbuf.st_size);
    if (buffer == NULL) {
        // Handle the error.
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    // Read the file contents into the buffer.
    ssize_t bytesRead = read(fd, buffer, statbuf.st_size);
    if (bytesRead == -1) {
        // Handle the error.
        perror("read");
        close(fd);
        free(buffer);
        return EXIT_FAILURE;
    }

    // Close the file.
    close(fd);

    // Print the file contents to the console.
    printf("%s", buffer);

    // Free the buffer.
    free(buffer);

    return EXIT_SUCCESS;
}