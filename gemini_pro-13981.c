//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of files and blocks
#define MAX_FILES 10
#define MAX_BLOCKS 100

// Define the file system structure
typedef struct {
    char name[32];
    int size;
    int blocks[MAX_BLOCKS];
} File;

// Define the block structure
typedef struct {
    int data;
    int next;
} Block;

// Create the file system
File files[MAX_FILES];
Block blocks[MAX_BLOCKS];

// Initialize the file system
void initFileSystem() {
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
void createFile(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, "") == 0) {
            strcpy(files[i].name, name);
            files[i].size = 0;
            for (int j = 0; j < MAX_BLOCKS; j++) {
                files[i].blocks[j] = -1;
            }
            break;
        }
    }
}

// Open an existing file
File *openFile(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return &files[i];
        }
    }

    return NULL;
}

// Write data to a file
void writeFile(File *file, int data) {
    int blockIndex = file->size / 4;
    int offset = file->size % 4;

    if (blockIndex >= MAX_BLOCKS) {
        printf("Error: File is full.\n");
        return;
    }

    if (file->blocks[blockIndex] == -1) {
        for (int i = 0; i < MAX_BLOCKS; i++) {
            if (blocks[i].next == -1) {
                file->blocks[blockIndex] = i;
                blocks[i].data = data;
                blocks[i].next = -1;
                break;
            }
        }
    } else {
        int currentBlock = file->blocks[blockIndex];
        while (blocks[currentBlock].next != -1) {
            currentBlock = blocks[currentBlock].next;
        }

        for (int i = 0; i < MAX_BLOCKS; i++) {
            if (blocks[i].next == -1) {
                blocks[currentBlock].next = i;
                blocks[i].data = data;
                blocks[i].next = -1;
                break;
            }
        }
    }

    file->size++;
}

// Read data from a file
int readFile(File *file, int index) {
    if (index >= file->size) {
        printf("Error: Index out of bounds.\n");
        return -1;
    }

    int blockIndex = index / 4;
    int offset = index % 4;

    int currentBlock = file->blocks[blockIndex];
    while (offset > 0) {
        currentBlock = blocks[currentBlock].next;
        offset--;
    }

    return blocks[currentBlock].data;
}

// Close a file
void closeFile(File *file) {
    // Do nothing
}

// Delete a file
void deleteFile(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].name, "");
            files[i].size = 0;
            for (int j = 0; j < MAX_BLOCKS; j++) {
                files[i].blocks[j] = -1;
            }
            break;
        }
    }
}

// Print the file system
void printFileSystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, "") != 0) {
            printf("File: %s, Size: %d\n", files[i].name, files[i].size);
            for (int j = 0; j < MAX_BLOCKS; j++) {
                if (files[i].blocks[j] != -1) {
                    printf("  Block %d: Data %d, Next %d\n", j, blocks[files[i].blocks[j]].data, blocks[files[i].blocks[j]].next);
                }
            }
        }
    }
}

int main() {
    // Initialize the file system
    initFileSystem();

    // Create a new file
    createFile("myfile.txt");

    // Open the file
    File *file = openFile("myfile.txt");

    // Write data to the file
    for (int i = 0; i < 10; i++) {
        writeFile(file, i);
    }

    // Read data from the file
    for (int i = 0; i < 10; i++) {
        printf("Data at index %d: %d\n", i, readFile(file, i));
    }

    // Close the file
    closeFile(file);

    // Delete the file
    deleteFile("myfile.txt");

    // Print the file system
    printFileSystem();

    return 0;
}