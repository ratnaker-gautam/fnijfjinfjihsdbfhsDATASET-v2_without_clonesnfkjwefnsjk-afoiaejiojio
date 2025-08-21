//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10)
#define BUFFER_SIZE (1024 * 1024)

int main(void)
{
    // Example 1: Creating and reading a large file
    char *file_path = "/home/user/large_file.txt";
    int fd;
    size_t file_size = 0;

    // Create the file
    if ((fd = open(file_path, O_CREAT | O_RDWR | O_TRUNC, 0644)) == -1) {
        perror("Failed to create file");
        return 1;
    }

    // Set the file size
    file_size = write(fd, "Hello, world!", 13);
    if (file_size == -1) {
        perror("Failed to write to file");
        close(fd);
        return 1;
    }

    // Close the file
    close(fd);

    // Read the entire file into memory
    char *buffer = mmap(NULL, file_size, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("Failed to mmap file");
        return 1;
    }

    // Print the contents of the file
    printf("File contents: %s\n", buffer);

    // Unmap the file from memory
    munmap(buffer, file_size);

    // Example 2: Handling large files with mmap
    char *file_path2 = "/home/user/large_file2.txt";
    int fd2;

    // Create the file
    if ((fd2 = open(file_path2, O_CREAT | O_RDWR | O_TRUNC, 0644)) == -1) {
        perror("Failed to create file");
        return 1;
    }

    // Set the file size
    file_size = write(fd2, "Hello, world!", 13);
    if (file_size == -1) {
        perror("Failed to write to file");
        close(fd2);
        return 1;
    }

    // Close the file
    close(fd2);

    // Map the file into memory
    char *buffer2 = mmap(NULL, file_size, PROT_READ, MAP_FILE | MAP_PRIVATE, fd2, 0);
    if (buffer2 == MAP_FAILED) {
        perror("Failed to mmap file");
        return 1;
    }

    // Print the contents of the file
    printf("File contents: %s\n", buffer2);

    // Unmap the file from memory
    munmap(buffer2, file_size);

    return 0;
}