//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system data structures

typedef struct inode {
    int size;        // Size in bytes
    int blocks[10];  // Pointers to data blocks
} inode;

typedef struct directory {
    char name[10];     // Name of directory
    int parent;        // Parent directory inode number
    int subdirs[10];   // Pointers to subdirectory inode numbers
    int files[10];     // Pointers to file inode numbers
} directory;

typedef struct disk {
    inode inodes[100];  // Inode table
    directory directories[10]; // Directory table
    char data[10000];    // Data blocks
} disk;

// File system operations

void create_file(disk *disk, char *filename) {
    // Find an available inode
    int i;
    for (i = 0; i < 100; i++) {
        if (disk->inodes[i].size == 0) {
            break;
        }
    }

    // Create the inode
    disk->inodes[i].size = 0;
    for (int j = 0; j < 10; j++) {
        disk->inodes[i].blocks[j] = -1;
    }

    // Find an available directory entry
    for (i = 0; i < 10; i++) {
        if (disk->directories[0].files[i] == -1) {
            break;
        }
    }

    // Create the directory entry
    strcpy(disk->directories[0].files[i], filename);
    disk->directories[0].files[i] = i;
}

void write_file(disk *disk, char *filename, char *data) {
    // Find the file inode
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(disk->directories[0].files[i], filename) == 0) {
            break;
        }
    }

    // Find an available data block
    int j;
    for (j = 0; j < 10000; j++) {
        if (disk->data[j] == '\0') {
            break;
        }
    }

    // Write the data to the data block
    strcpy(&disk->data[j], data);

    // Update the inode
    disk->inodes[i].blocks[0] = j;
    disk->inodes[i].size = strlen(data);
}

void read_file(disk *disk, char *filename) {
    // Find the file inode
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(disk->directories[0].files[i], filename) == 0) {
            break;
        }
    }

    // Read the data from the data block
    char data[disk->inodes[i].size + 1];
    strcpy(data, &disk->data[disk->inodes[i].blocks[0]]);

    // Print the data
    printf("%s\n", data);
}

// Main function

int main() {
    // Create a disk
    disk disk;

    // Create a file
    create_file(&disk, "test.txt");

    // Write data to the file
    write_file(&disk, "test.txt", "Hello, world!");

    // Read data from the file
    read_file(&disk, "test.txt");

    return 0;
}