//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <fcntl.h>

#define MAX_MEMORY 1024 * 1024 * 10

struct memory_block {
    void *start;
    size_t size;
    size_t used;
};

int main() {
    // Create an array to store the memory blocks
    struct memory_block *blocks = calloc(MAX_MEMORY, sizeof(struct memory_block));

    // Set up the memory mapping for the program
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    void *addr = mmap(NULL, MAX_MEMORY, PROT_READ | PROT_WRITE, MAP_FILE | MAP_PRIVATE, fd, 0);

    // Loop until the user presses Ctrl+C
    while (1) {
        // Calculate the current RAM usage
        size_t total_used = 0;
        for (int i = 0; i < MAX_MEMORY; i++) {
            if (blocks[i].used > 0) {
                total_used += blocks[i].used;
            }
        }

        // Print the RAM usage
        printf("RAM usage: %zu bytes (%.2f%% of total)\n", total_used, (float)total_used / (float)MAX_MEMORY * 100);

        // Sleep for a bit to avoid overloading the system
        sleep(1);
    }

    // Clean up the memory mapping
    munmap(addr, MAX_MEMORY);
    close(fd);

    // Free the memory blocks array
    free(blocks);

    return 0;
}

// This function is called whenever a memory block is allocated or freed
void update_block(struct memory_block *block, size_t size) {
    // Update the block's used memory
    block->used += size;

    // Check if the block is fully used
    if (block->used >= block->size) {
        // If so, mark the block as fully used
        block->used = block->size;
    }
}

// This function is called whenever a memory block is freed
void free_block(struct memory_block *block) {
    // Decrease the block's used memory
    block->used -= block->size;

    // Check if the block is no longer in use
    if (block->used == 0) {
        // If so, mark the block as free
        block->start = NULL;
    }
}