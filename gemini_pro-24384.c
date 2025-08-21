//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Disk size
#define DISK_SIZE 1024

// Block size
#define BLOCK_SIZE 64

// Number of blocks per disk
#define NUM_BLOCKS (DISK_SIZE / BLOCK_SIZE)

// File system structure
typedef struct {
    char name[8];
    int size;
    int start_block;
} file_t;

// Disk data
char disk[DISK_SIZE];

// File system data
file_t files[10];

// Current directory
int current_dir = 0;

// Function to initialize the disk
void init_disk() {
    memset(disk, 0, DISK_SIZE);
}

// Function to create a new file
void create_file(char *name, int size) {
    // Find a free block
    int block = 0;
    while (block < NUM_BLOCKS && disk[block] != 0) {
        block++;
    }

    // If no free block was found, return an error
    if (block == NUM_BLOCKS) {
        printf("Error: No free blocks available.\n");
        return;
    }

    // Create the file
    file_t file;
    strncpy(file.name, name, 8);
    file.size = size;
    file.start_block = block;

    // Write the file to the disk
    memcpy(&disk[block], &file, sizeof(file));

    // Add the file to the file system
    files[current_dir] = file;
    current_dir++;
}

// Function to delete a file
void delete_file(char *name) {
    // Find the file
    int i;
    for (i = 0; i < current_dir; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // If the file was not found, return an error
    if (i == current_dir) {
        printf("Error: File not found.\n");
        return;
    }

    // Delete the file from the disk
    memset(&disk[files[i].start_block], 0, files[i].size);

    // Remove the file from the file system
    for (i++; i < current_dir; i++) {
        files[i - 1] = files[i];
    }
    current_dir--;
}

// Function to list the files in the current directory
void list_files() {
    int i;
    for (i = 0; i < current_dir; i++) {
        printf("%s\n", files[i].name);
    }
}

// Function to change the current directory
void change_directory(char *name) {
    // Find the directory
    int i;
    for (i = 0; i < current_dir; i++) {
        if (strcmp(files[i].name, name) == 0) {
            break;
        }
    }

    // If the directory was not found, return an error
    if (i == current_dir) {
        printf("Error: Directory not found.\n");
        return;
    }

    // Change the current directory
    current_dir = i;
}

// Main function
int main() {
    // Initialize the disk
    init_disk();

    // Create some files
    create_file("FILE1", 100);
    create_file("FILE2", 200);
    create_file("FILE3", 300);

    // List the files in the current directory
    list_files();

    // Change the current directory
    change_directory("FILE2");

    // List the files in the current directory
    list_files();

    // Delete a file
    delete_file("FILE1");

    // List the files in the current directory
    list_files();

    return 0;
}