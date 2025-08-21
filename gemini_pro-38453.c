//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: light-weight
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[])
{
    // Check for correct usage
    if (argc != 4) {
        fprintf(stderr, "Usage: %s source_file dest_file backup_file\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the source, destination, and backup files
    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    int dest_fd = open(argv[2], O_WRONLY | O_TRUNC | O_CREAT, 0644);
    if (dest_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    int backup_fd = open(argv[3], O_WRONLY | O_TRUNC | O_CREAT, 0644);
    if (backup_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Copy the source file to the destination file
    char buf[BUF_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(src_fd, buf, BUF_SIZE)) > 0) {
        if (write(dest_fd, buf, bytes_read) != bytes_read) {
            perror("write");
            return EXIT_FAILURE;
        }
    }
    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Copy the source file to the backup file
    lseek(src_fd, 0, SEEK_SET);
    while ((bytes_read = read(src_fd, buf, BUF_SIZE)) > 0) {
        if (write(backup_fd, buf, bytes_read) != bytes_read) {
            perror("write");
            return EXIT_FAILURE;
        }
    }
    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the files
    close(src_fd);
    close(dest_fd);
    close(backup_fd);

    return EXIT_SUCCESS;
}