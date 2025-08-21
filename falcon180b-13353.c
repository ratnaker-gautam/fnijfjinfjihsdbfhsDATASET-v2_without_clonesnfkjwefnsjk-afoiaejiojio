//Falcon-180B DATASET v1.0 Category: File handling ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 1024

int main() {
    int fd;
    char *filename = "example.txt";
    char buffer[BUF_SIZE];
    off_t file_size;

    // Open the file in read-only mode
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Get the file size
    if (fstat(fd, &file_size) == -1) {
        perror("fstat");
        exit(1);
    }

    // Read the file into a buffer
    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("lseek");
        exit(1);
    }

    while (file_size > 0) {
        int bytes_read = read(fd, buffer, BUF_SIZE);
        if (bytes_read == -1) {
            perror("read");
            exit(1);
        }

        printf("%s", buffer);

        file_size -= bytes_read;
    }

    // Close the file
    if (close(fd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}