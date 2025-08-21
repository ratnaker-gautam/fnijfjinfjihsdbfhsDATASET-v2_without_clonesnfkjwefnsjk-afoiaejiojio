//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int src_fd, dst_fd;
    char buffer[4096];
    ssize_t bytes_read, bytes_written;

    // Open the source file for reading.
    if ((src_fd = open(argv[1], O_RDONLY)) == -1) {
        perror("open() failed");
        exit(EXIT_FAILURE);
    }

    // Open the destination file for writing.
    if ((dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1) {
        perror("open() failed");
        exit(EXIT_FAILURE);
    }

    // Copy the data from the source file to the destination file.
    while ((bytes_read = read(src_fd, buffer, sizeof(buffer))) > 0) {
        if ((bytes_written = write(dst_fd, buffer, bytes_read)) != bytes_read) {
            perror("write() failed");
            exit(EXIT_FAILURE);
        }
    }

    if (bytes_read == -1) {
        perror("read() failed");
        exit(EXIT_FAILURE);
    }

    // Close the files.
    close(src_fd);
    close(dst_fd);

    printf("File backup complete.\n");

    return EXIT_SUCCESS;
}