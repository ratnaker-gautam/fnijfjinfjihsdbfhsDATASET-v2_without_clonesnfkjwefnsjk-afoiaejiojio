//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <fcntl.h>

#define MAP_SIZE 4096
#define BUFFER_SIZE 256

int main() {
    // Create a map of size MAP_SIZE
    int fd = syscall(SYS_mmap, NULL, MAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE, -1, 0);
    if (fd < 0) {
        perror("mmap failed");
        return 1;
    }

    // Set up a buffer of size BUFFER_SIZE
    char *buffer = malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        perror("malloc failed");
        return 1;
    }

    // Write some data to the map
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 'A' + i % 26;
    }

    // Unmap the buffer
    munmap(buffer, BUFFER_SIZE);

    // Map the buffer again
    buffer = mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    // Overwrite some data in the map
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 'B' + i % 26;
    }

    // Unmap the buffer again
    munmap(buffer, BUFFER_SIZE);

    // Map the buffer once more
    buffer = mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    // Print the contents of the map
    for (int i = 0; i < BUFFER_SIZE; i++) {
        printf("%c", buffer[i]);
    }

    // Unmap the buffer finally
    munmap(buffer, BUFFER_SIZE);

    return 0;
}