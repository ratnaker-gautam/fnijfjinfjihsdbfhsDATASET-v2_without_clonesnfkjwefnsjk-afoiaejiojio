//GEMINI-pro DATASET v1.0 Category: File handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <poll.h>

#define BUF_SIZE 1024

int main() {
    // Open a file for asynchronous I/O
    int fd = open("file.txt", O_RDWR | O_ASYNC);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Create a buffer for reading and writing
    char buf[BUF_SIZE];

    // Create a pollfd structure for the file descriptor
    struct pollfd pfd;
    pfd.fd = fd;
    pfd.events = POLLIN | POLLOUT;

    // Poll the file descriptor until data is available
    while (1) {
        int ret = poll(&pfd, 1, -1);
        if (ret == -1) {
            perror("poll");
            return EXIT_FAILURE;
        }

        // Check if there is data to read
        if (pfd.revents & POLLIN) {
            // Read data from the file
            int bytes_read = read(fd, buf, BUF_SIZE);
            if (bytes_read == -1) {
                perror("read");
                return EXIT_FAILURE;
            }

            // Process the data
            printf("Read %d bytes from file: %s\n", bytes_read, buf);
        }

        // Check if there is data to write
        if (pfd.revents & POLLOUT) {
            // Write data to the file
            int bytes_written = write(fd, buf, BUF_SIZE);
            if (bytes_written == -1) {
                perror("write");
                return EXIT_FAILURE;
            }

            // Process the data
            printf("Wrote %d bytes to file: %s\n", bytes_written, buf);
        }
    }

    // Close the file
    close(fd);

    return EXIT_SUCCESS;
}