//GEMINI-pro DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

// Define the maximum size of the buffer
#define BUF_SIZE 1024

// Main function
int main(int argc, char *argv[]) {

    // Check if the number of arguments is correct
    if (argc != 3) {
        fprintf(stderr, "Usage: %s [source file] [destination file]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the source file
    int fd_source = open(argv[1], O_RDONLY);
    if (fd_source == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Open the destination file
    int fd_destination = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_destination == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Create a buffer
    char buffer[BUF_SIZE];

    // Read from the source file and write to the destination file
    int bytes_read;
    while ((bytes_read = read(fd_source, buffer, BUF_SIZE)) > 0) {
        if (write(fd_destination, buffer, bytes_read) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Check for errors
    if (bytes_read == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close the files
    if (close(fd_source) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    if (close(fd_destination) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    // Exit successfully
    return EXIT_SUCCESS;
}