//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 512

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the input file.
    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Open the output file.
    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd == -1) {
        perror("open");
        close(input_fd);
        return EXIT_FAILURE;
    }

    // Read the input file in chunks and write it to the output file.
    char buf[BUFSIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(input_fd, buf, BUFSIZE)) > 0) {
        if (write(output_fd, buf, bytes_read) == -1) {
            perror("write");
            close(input_fd);
            close(output_fd);
            return EXIT_FAILURE;
        }
    }

    if (bytes_read == -1) {
        perror("read");
        close(input_fd);
        close(output_fd);
        return EXIT_FAILURE;
    }

    // Close the files.
    close(input_fd);
    close(output_fd);

    return EXIT_SUCCESS;
}