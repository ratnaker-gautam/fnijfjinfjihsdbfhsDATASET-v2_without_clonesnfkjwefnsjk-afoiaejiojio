//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUFFER_SIZE 4096

int main() {
    // Open a file in read-write mode
    int fd = open("example.txt", O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Set the file size limit to 100 MB
    struct stat stat_buf;
    fstat(fd, &stat_buf);
    stat_buf.st_size = 100 * 1024 * 1024;
    if (fchmod(fd, stat_buf.st_mode) == -1) {
        perror("Error setting file size limit");
        return 1;
    }

    // Map the file into memory
    void* mapped_addr = mmap(NULL, stat_buf.st_size, PROT_READ | PROT_WRITE, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (mapped_addr == MAP_FAILED) {
        perror("Error mapping file into memory");
        return 1;
    }

    // Write some data to the file
    char* data = "Hello, world!";
    size_t written = write(fd, data, strlen(data));
    if (written != strlen(data)) {
        perror("Error writing data to file");
        munmap(mapped_addr, stat_buf.st_size);
        return 1;
    }

    // Unmap the file from memory
    munmap(mapped_addr, stat_buf.st_size);

    // Close the file
    close(fd);

    return 0;
}