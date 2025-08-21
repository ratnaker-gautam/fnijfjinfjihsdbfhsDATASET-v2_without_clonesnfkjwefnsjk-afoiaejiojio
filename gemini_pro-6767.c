//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system structure
typedef struct {
    char name[16];        // File name
    int size;            // File size in bytes
    int block_start;    // Starting block number
} file_t;

// Disk structure
typedef struct {
    int num_blocks;      // Number of blocks on the disk
    int block_size;      // Size of each block in bytes
    int num_files;       // Number of files on the disk
    file_t files[10];   // Array of files
} disk_t;

// Initialize the disk
void disk_init(disk_t *disk) {
    disk->num_blocks = 100;
    disk->block_size = 1024;
    disk->num_files = 0;
}

// Create a new file on the disk
int create_file(disk_t *disk, char *name, int size) {
    // Check if there is enough space on the disk
    if (disk->num_files >= 10) {
        return -1;
    }

    // Find a free block for the file
    int block_start = -1;
    for (int i = 0; i < disk->num_blocks; i++) {
        if (disk->files[i].size == 0) {
            block_start = i;
            break;
        }
    }

    // If there is no free block, return -1
    if (block_start == -1) {
        return -1;
    }

    // Create the file
    file_t file;
    strcpy(file.name, name);
    file.size = size;
    file.block_start = block_start;

    // Add the file to the disk
    disk->files[disk->num_files++] = file;

    return 0;
}

// Delete a file from the disk
int delete_file(disk_t *disk, char *name) {
    // Find the file
    int index = -1;
    for (int i = 0; i < disk->num_files; i++) {
        if (strcmp(disk->files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the file was not found, return -1
    if (index == -1) {
        return -1;
    }

    // Delete the file
    disk->files[index].size = 0;
    disk->files[index].block_start = -1;

    // Move all the files after the deleted file forward
    for (int i = index + 1; i < disk->num_files; i++) {
        disk->files[i - 1] = disk->files[i];
    }

    // Decrement the number of files on the disk
    disk->num_files--;

    return 0;
}

// List all the files on the disk
void list_files(disk_t *disk) {
    for (int i = 0; i < disk->num_files; i++) {
        printf("%s (%d bytes)\n", disk->files[i].name, disk->files[i].size);
    }
}

// Main function
int main() {
    // Initialize the disk
    disk_t disk;
    disk_init(&disk);

    // Create some files
    create_file(&disk, "file1.txt", 1024);
    create_file(&disk, "file2.txt", 2048);
    create_file(&disk, "file3.txt", 3072);

    // List the files
    printf("Files on the disk:\n");
    list_files(&disk);

    // Delete a file
    delete_file(&disk, "file2.txt");

    // List the files again
    printf("Files on the disk after deleting file2.txt:\n");
    list_files(&disk);

    return 0;
}