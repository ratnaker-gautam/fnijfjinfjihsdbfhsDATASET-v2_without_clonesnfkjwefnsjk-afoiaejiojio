//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Block size
#define BLOCK_SIZE 1024

// File system size
#define FS_SIZE 100 * 1024 * 1024

// Number of files
#define NUM_FILES 1000

// Maximum file size
#define MAX_FILE_SIZE 100 * 1024

// File system data structure
typedef struct File {
    char *name;
    int size;
    int start_block;
    int num_blocks;
} File;

// File system
File files[NUM_FILES];

// Free block list
int free_blocks[FS_SIZE / BLOCK_SIZE];

// Initialize the file system
void init_fs() {
    // Initialize the free block list
    for (int i = 0; i < FS_SIZE / BLOCK_SIZE; i++) {
        free_blocks[i] = 1;
    }

    // Create the files
    for (int i = 0; i < NUM_FILES; i++) {
        // Generate a random file name
        char name[16];
        sprintf(name, "file%d", i);

        // Generate a random file size
        int size = rand() % MAX_FILE_SIZE;

        // Allocate blocks for the file
        int start_block = rand() % (FS_SIZE / BLOCK_SIZE - size / BLOCK_SIZE);
        int num_blocks = size / BLOCK_SIZE + (size % BLOCK_SIZE != 0);

        for (int j = start_block; j < start_block + num_blocks; j++) {
            free_blocks[j] = 0;
        }

        // Create the file
        File file = {
            .name = name,
            .size = size,
            .start_block = start_block,
            .num_blocks = num_blocks,
        };

        files[i] = file;
    }
}

// Print the file system
void print_fs() {
    printf("File system:\n");
    for (int i = 0; i < NUM_FILES; i++) {
        File file = files[i];
        printf("  %s (%d bytes, %d blocks, starting at block %d)\n", file.name, file.size, file.num_blocks, file.start_block);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the file system
    init_fs();

    // Print the file system
    print_fs();

    return 0;
}