//GEMINI-pro DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd_source, fd_destination;
    char buffer[1024];
    ssize_t bytes_read, bytes_written;

    // Open the source file for reading.
    fd_source = open(argv[1], O_RDONLY);
    if (fd_source == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Open the destination file for writing.
    fd_destination = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (fd_destination == -1) {
        perror("open");
        close(fd_source);
        return EXIT_FAILURE;
    }

    // Copy the data from the source file to the destination file.
    while ((bytes_read = read(fd_source, buffer, sizeof(buffer))) > 0) {
        bytes_written = write(fd_destination, buffer, bytes_read);
        if (bytes_written == -1) {
            perror("write");
            close(fd_source);
            close(fd_destination);
            return EXIT_FAILURE;
        }
    }

    if (bytes_read == -1) {
        perror("read");
        close(fd_source);
        close(fd_destination);
        return EXIT_FAILURE;
    }

    // Close the files.
    close(fd_source);
    close(fd_destination);

    return EXIT_SUCCESS;
}