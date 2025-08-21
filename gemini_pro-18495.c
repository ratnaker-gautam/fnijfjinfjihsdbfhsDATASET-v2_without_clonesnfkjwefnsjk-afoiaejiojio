//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// File system simulator

// Define the maximum number of files and blocks
#define MAX_FILES 100
#define MAX_BLOCKS 1000

// Define the file system structure
typedef struct {
    char name[32];
    int size;
    int blocks[MAX_BLOCKS];
} file;

// Define the block structure
typedef struct {
    int used;
    int file_index;
    int block_index;
} block;

// Create the file system
file files[MAX_FILES];
block blocks[MAX_BLOCKS];

// Initialize the file system
void init_fs() {
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(files[i].name, "");
        files[i].size = 0;
        for (int j = 0; j < MAX_BLOCKS; j++) {
            files[i].blocks[j] = -1;
        }
    }

    for (int i = 0; i < MAX_BLOCKS; i++) {
        blocks[i].used = 0;
        blocks[i].file_index = -1;
        blocks[i].block_index = -1;
    }
}

// Create a new file
void create_file(char *name, int size) {
    // Find an empty file slot
    int file_index = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, "") == 0) {
            file_index = i;
            break;
        }
    }

    // If no empty file slot is found, return an error
    if (file_index == -1) {
        printf("Error: No empty file slots available.\n");
        return;
    }

    // Copy the file name and size to the file slot
    strcpy(files[file_index].name, name);
    files[file_index].size = size;

    // Allocate blocks for the file
    int blocks_needed = (size + 4095) / 4096;
    int block_index = -1;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (blocks[i].used == 0) {
            blocks[i].used = 1;
            blocks[i].file_index = file_index;
            blocks[i].block_index = block_index;

            files[file_index].blocks[block_index] = i;

            block_index++;

            if (block_index == blocks_needed) {
                break;
            }
        }
    }

    // If not enough blocks are found, return an error
    if (block_index != blocks_needed) {
        printf("Error: Not enough blocks available.\n");
        return;
    }

    printf("File %s created successfully.\n", name);
}

// Delete a file
void delete_file(char *name) {
    // Find the file index
    int file_index = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            file_index = i;
            break;
        }
    }

    // If the file is not found, return an error
    if (file_index == -1) {
        printf("Error: File not found.\n");
        return;
    }

    // Free the blocks used by the file
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (files[file_index].blocks[i] != -1) {
            blocks[files[file_index].blocks[i]].used = 0;
            blocks[files[file_index].blocks[i]].file_index = -1;
            blocks[files[file_index].blocks[i]].block_index = -1;
        }
    }

    // Clear the file slot
    strcpy(files[file_index].name, "");
    files[file_index].size = 0;
    for (int j = 0; j < MAX_BLOCKS; j++) {
        files[file_index].blocks[j] = -1;
    }

    printf("File %s deleted successfully.\n", name);
}

// List the files in the file system
void list_files() {
    printf("Files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, "") != 0) {
            printf("  %s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

// Print the file system map
void print_map() {
    printf("File system map:\n");
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (blocks[i].used == 1) {
            printf("  Block %d: Used by file %s\n", i, files[blocks[i].file_index].name);
        } else {
            printf("  Block %d: Free\n", i);
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the file system
    init_fs();

    // Create some files
    create_file("file1.txt", 1024);
    create_file("file2.txt", 2048);
    create_file("file3.txt", 4096);

    // List the files in the file system
    list_files();

    // Print the file system map
    print_map();

    // Delete a file
    delete_file("file2.txt");

    // List the files in the file system
    list_files();

    // Print the file system map
    print_map();

    return 0;
}