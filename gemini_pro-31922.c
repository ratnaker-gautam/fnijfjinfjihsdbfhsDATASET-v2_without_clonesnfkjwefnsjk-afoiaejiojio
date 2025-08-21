//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: expert-level
// A simple shared memory example in C using POSIX shared memory APIs

#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>

// Define the name of the shared memory object
#define SHARED_MEMORY_NAME "myshm"

int main() {
    // Open the shared memory object
    int shm_fd = shm_open(SHARED_MEMORY_NAME, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(1);
    }

    // Resize the shared memory object to the desired size
    int shm_size = 4096;
    if (ftruncate(shm_fd, shm_size) == -1) {
        perror("ftruncate");
        exit(1);
    }

    // Map the shared memory object into the address space of the current process
    void *shm_ptr = mmap(NULL, shm_size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm_ptr == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    // Write data to the shared memory object
    sprintf(shm_ptr, "Hello from process %d", getpid());

    // Wait for another process to read the data
    printf("Waiting for another process to read the data...\n");
    getchar();

    // Unmap the shared memory object from the address space of the current process
    if (munmap(shm_ptr, shm_size) == -1) {
        perror("munmap");
        exit(1);
    }

    // Close the shared memory object
    if (close(shm_fd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}