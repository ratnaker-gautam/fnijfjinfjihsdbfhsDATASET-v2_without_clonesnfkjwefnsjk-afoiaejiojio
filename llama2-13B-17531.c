//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 4096

int main(void)
{
    char filename[] = "example.txt";
    char buffer[BUFFER_SIZE];
    off_t file_size;
    int fd;

    // Open the file in read-only mode
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Get the file size
    file_size = lseek(fd, 0, SEEK_END);
    if (file_size == -1) {
        perror("Error seeking to end of file");
        close(fd);
        return 1;
    }

    // Create a memory-mapped file
    int mmap_fd = mmap(NULL, file_size, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (mmap_fd == -1) {
        perror("Error creating memory-mapped file");
        close(fd);
        return 1;
    }

    // Read the file into a buffer
    read(mmap_fd, buffer, BUFFER_SIZE);
    close(mmap_fd);

    // Print the contents of the buffer
    printf("%s", buffer);

    // Close the file descriptor
    close(fd);

    return 0;
}