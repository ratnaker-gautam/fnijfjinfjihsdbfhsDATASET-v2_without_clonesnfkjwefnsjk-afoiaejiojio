//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define BUFFER_SIZE 4096

int main() {
    // Open the file in read-only mode
    int fd = open("example.txt", O_RDONLY, 0644);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Check if the file exists
    if (access(fd, F_OK) == -1) {
        perror("File does not exist");
        close(fd);
        return 1;
    }

    // Get the file size
    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1) {
        perror("Error seeking to end of file");
        close(fd);
        return 1;
    }

    // Allocate memory for the file contents
    char* buffer = malloc(file_size);
    if (buffer == NULL) {
        perror("Error allocating memory for file contents");
        close(fd);
        return 1;
    }

    // Read the file contents into the buffer
    ssize_t read_size = read(fd, buffer, file_size);
    if (read_size == -1) {
        perror("Error reading file contents");
        free(buffer);
        close(fd);
        return 1;
    }

    // Check if the read was successful
    if (read_size != file_size) {
        fprintf(stderr, "Error: Not all data was read\n");
        free(buffer);
        close(fd);
        return 1;
    }

    // Print the file contents
    printf("File contents:\n%s\n", buffer);

    // Free the memory allocated for the buffer
    free(buffer);

    // Close the file descriptor
    close(fd);

    return 0;
}