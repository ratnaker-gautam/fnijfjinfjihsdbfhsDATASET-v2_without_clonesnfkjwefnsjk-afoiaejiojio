//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files and blocks
#define MAX_FILES 10
#define MAX_BLOCKS 100

// Define the file system structure
typedef struct {
    char name[32];        // Name of the file
    int size;            // Size of the file in blocks
    int blocks[MAX_BLOCKS]; // Array of block numbers
} file_t;

// Define the block structure
typedef struct {
    int data;           // Data stored in the block
    int next;           // Next block in the file
} block_t;

// Define the file system
file_t files[MAX_FILES];
block_t blocks[MAX_BLOCKS];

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
        blocks[i].data = 0;
        blocks[i].next = -1;
    }
}

// Create a new file
int create_file(char *name) {
    // Check if the file already exists
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return -1;
        }
    }

    // Find an empty file slot
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strlen(files[i].name) == 0) {
            break;
        }
    }

    // If no empty slot is found, return an error
    if (i == MAX_FILES) {
        return -1;
    }

    // Create the file
    strcpy(files[i].name, name);
    files[i].size = 0;

    return 0;
}

// Delete a file
int delete_file(char *name) {
    // Check if the file exists
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // If the file does not exist, return an error
    if (i == MAX_FILES) {
        return -1;
    }

    // Delete the file
    strcpy(files[i].name, "");
    files[i].size = 0;
    for (int j = 0; j < MAX_BLOCKS; j++) {
        files[i].blocks[j] = -1;
    }

    return 0;
}

// Write data to a file
int write_file(char *name, char *data, int size) {
    // Check if the file exists
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // If the file does not exist, return an error
    if (i == MAX_FILES) {
        return -1;
    }

    // Check if there is enough space in the file
    if (files[i].size + size > MAX_BLOCKS) {
        return -1;
    }

    // Find an empty block
    int block;
    for (block = 0; block < MAX_BLOCKS; block++) {
        if (blocks[block].data == 0) {
            break;
        }
    }

    // If no empty block is found, return an error
    if (block == MAX_BLOCKS) {
        return -1;
    }

    // Write the data to the block
    blocks[block].data = size;
    memcpy(&blocks[block].data, data, size);

    // Add the block to the file
    files[i].blocks[files[i].size] = block;
    files[i].size++;

    return 0;
}

// Read data from a file
int read_file(char *name, char *data, int size) {
    // Check if the file exists
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // If the file does not exist, return an error
    if (i == MAX_FILES) {
        return -1;
    }

    // Check if the size is valid
    if (size > files[i].size) {
        return -1;
    }

    // Read the data from the file
    memcpy(data, &blocks[files[i].blocks[0]].data, size);

    return 0;
}

// Print the file system
void print_fs() {
    printf("File System:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (strlen(files[i].name) > 0) {
            printf("  %s (%d blocks): ", files[i].name, files[i].size);
            for (int j = 0; j < files[i].size; j++) {
                printf("%d ", files[i].blocks[j]);
            }
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize the file system
    init_fs();

    // Create a file
    create_file("file1");

    // Write data to the file
    write_file("file1", "Hello, world!", 13);

    // Read data from the file
    char data[13];
    read_file("file1", data, 13);

    // Print the data
    printf("Data: %s\n", data);

    // Print the file system
    print_fs();

    return 0;
}