//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>

#define BLOCK_SIZE 512 // 512 bytes per block
#define NUM_BLOCKS 1024 // 1024 blocks

// Simulated disk
static char disk[NUM_BLOCKS][BLOCK_SIZE];

// Simulated directory
static struct {
    char name[32]; // Filename
    uint32_t block; // Block number of file's first block
    uint32_t size; // File size in bytes
} directory[16];

// Simulated file descriptor
static struct {
    uint32_t block; // Current block number
    uint32_t offset; // Current offset within block
} file_descriptor;

// Initialize the file system
void fs_init() {
    memset(disk, 0, sizeof(disk)); // Clear disk
    memset(directory, 0, sizeof(directory)); // Clear directory
}

// Create a file
int fs_create(const char *name) {
    // Find a free directory entry
    for (int i = 0; i < 16; i++) {
        if (directory[i].name[0] == '\0') {
            // Found a free entry
            strncpy(directory[i].name, name, sizeof(directory[i].name)); // Copy filename
            directory[i].block = 0; // Set first block to 0
            directory[i].size = 0; // Set file size to 0
            return 0; // Success
        }
    }

    // No free directory entries available
    return -ENOSPC;
}

// Open a file
int fs_open(const char *name) {
    // Find the file in the directory
    for (int i = 0; i < 16; i++) {
        if (strcmp(directory[i].name, name) == 0) {
            // Found the file
            file_descriptor.block = directory[i].block; // Set current block to file's first block
            file_descriptor.offset = 0; // Set current offset to 0
            return 0; // Success
        }
    }

    // File not found
    return -ENOENT;
}

// Read from a file
int fs_read(char *buffer, uint32_t count) {
    // Check if there is enough data left in the file
    if (file_descriptor.offset + count > directory[file_descriptor.block].size) {
        // End of file reached
        return -EOF;
    }

    // Read data from the disk
    uint32_t bytes_read = 0;
    while (count > 0) {
        // Copy data from the current block
        uint32_t bytes_left_in_block = BLOCK_SIZE - file_descriptor.offset;
        uint32_t bytes_to_copy = (bytes_left_in_block < count) ? bytes_left_in_block : count;
        memcpy(buffer, &disk[file_descriptor.block][file_descriptor.offset], bytes_to_copy);
        buffer += bytes_to_copy;
        bytes_read += bytes_to_copy;
        count -= bytes_to_copy;

        // Advance to the next block
        file_descriptor.offset = 0;
        file_descriptor.block++;
    }

    return bytes_read;
}

// Write to a file
int fs_write(const char *buffer, uint32_t count) {
    // Check if there is enough space left on the disk
    if (file_descriptor.offset + count > NUM_BLOCKS * BLOCK_SIZE) {
        // Disk full
        return -ENOSPC;
    }

    // Write data to the disk
    uint32_t bytes_written = 0;
    while (count > 0) {
        // Copy data to the current block
        uint32_t bytes_left_in_block = BLOCK_SIZE - file_descriptor.offset;
        uint32_t bytes_to_copy = (bytes_left_in_block < count) ? bytes_left_in_block : count;
        memcpy(&disk[file_descriptor.block][file_descriptor.offset], buffer, bytes_to_copy);
        buffer += bytes_to_copy;
        bytes_written += bytes_to_copy;
        count -= bytes_to_copy;

        // Advance to the next block
        file_descriptor.offset += bytes_written;
        if (file_descriptor.offset == BLOCK_SIZE) {
            file_descriptor.block++;
            file_descriptor.offset = 0;
        }
    }

    // Update file size
    if (file_descriptor.offset > directory[file_descriptor.block].size) {
        directory[file_descriptor.block].size = file_descriptor.offset;
    }

    return bytes_written;
}

// Close a file
int fs_close() {
    // Reset file descriptor
    file_descriptor.block = 0;
    file_descriptor.offset = 0;

    return 0;
}

// Delete a file
int fs_delete(const char *name) {
    // Find the file in the directory
    for (int i = 0; i < 16; i++) {
        if (strcmp(directory[i].name, name) == 0) {
            // Found the file
            directory[i].name[0] = '\0'; // Clear filename
            directory[i].block = 0; // Set first block to 0
            directory[i].size = 0; // Set file size to 0
            return 0; // Success
        }
    }

    // File not found
    return -ENOENT;
}

// List files in the directory
void fs_ls() {
    for (int i = 0; i < 16; i++) {
        if (directory[i].name[0] != '\0') {
            printf("%s\n", directory[i].name);
        }
    }
}

// Test the file system
int main() {
    fs_init(); // Initialize the file system

    // Create a file
    fs_create("test.txt");

    // Open the file
    fs_open("test.txt");

    // Write data to the file
    fs_write("Hello, world!\n", 13);

    // Read data from the file
    char buffer[1024];
    fs_read(buffer, sizeof(buffer));

    // Close the file
    fs_close();

    // List files in the directory
    fs_ls();

    // Delete the file
    fs_delete("test.txt");

    return 0;
}