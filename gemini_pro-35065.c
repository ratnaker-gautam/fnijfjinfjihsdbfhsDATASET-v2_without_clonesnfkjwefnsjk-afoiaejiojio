//GEMINI-pro DATASET v1.0 Category: System administration ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char buf[BUF_SIZE];
    int src_fd, dst_fd;
    ssize_t nread, nwritten;

    // Open the source file for reading
    src_fd = open(argv[1], O_RDONLY);
    if (src_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Open the destination file for writing
    dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Copy the contents of the source file to the destination file in a loop
    while ((nread = read(src_fd, buf, BUF_SIZE)) > 0) {
        nwritten = write(dst_fd, buf, nread);
        if (nwritten != nread) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    if (nread == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close the source and destination files
    close(src_fd);
    close(dst_fd);

    return EXIT_SUCCESS;
}