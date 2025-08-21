//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }

    char *source_file = argv[1];
    char *dest_file = argv[2];

    int source_fd = open(source_file, O_RDONLY);
    if (source_fd == -1) {
        printf("Error: Could not open source file %s\n", source_file);
        return 1;
    }

    int dest_fd = open(dest_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd == -1) {
        printf("Error: Could not open destination file %s\n", dest_file);
        close(source_fd);
        return 1;
    }

    char buffer[BUF_SIZE];
    ssize_t bytes_read, bytes_written;

    while ((bytes_read = read(source_fd, buffer, BUF_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written!= bytes_read) {
            printf("Error: Failed to write to destination file %s\n", dest_file);
            close(source_fd);
            close(dest_fd);
            unlink(dest_file);
            return 1;
        }
    }

    printf("Files synchronized successfully!\n");

    close(source_fd);
    close(dest_fd);

    return 0;
}