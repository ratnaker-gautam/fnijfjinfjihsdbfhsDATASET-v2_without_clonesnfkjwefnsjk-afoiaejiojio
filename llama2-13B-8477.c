//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define BUFFER_SIZE 4096

int main() {
    // Open the file in read-only mode
    int fd = open("example.txt", O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Check the file's size
    struct stat file_stat;
    fstat(fd, &file_stat);
    if (file_stat.st_size == 0) {
        printf("File is empty\n");
    } else {
        printf("File size: %zu bytes\n", file_stat.st_size);
    }

    // Read the file into a buffer
    char buffer[BUFFER_SIZE];
    ssize_t read_size = read(fd, buffer, BUFFER_SIZE);
    if (read_size == -1) {
        perror("Error reading from file");
        close(fd);
        return 1;
    }

    // Check for errors and handle them safely
    if (read_size == 0) {
        printf("End of file reached\n");
    } else if (read_size < BUFFER_SIZE) {
        printf("Read %zd bytes\n", read_size);
    } else {
        printf("Error reading from file\n");
    }

    // Close the file descriptor
    close(fd);

    // Unmap the file's memory mapping
    if (munmap(buffer, read_size) == -1) {
        perror("Error unmapping file");
    }

    return 0;
}