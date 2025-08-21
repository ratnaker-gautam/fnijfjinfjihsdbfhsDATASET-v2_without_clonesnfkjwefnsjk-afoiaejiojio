//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files and blocks
#define MAX_FILES 10
#define MAX_BLOCKS 100

// Define the file system structure
typedef struct {
    char name[32];
    int size;
    int blocks[MAX_BLOCKS];
} file;

// Define the file system
file files[MAX_FILES];

// Define the block bitmap
int block_bitmap[MAX_BLOCKS];

// Initialize the file system
void init_fs() {
    // Initialize the files
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(files[i].name, "");
        files[i].size = 0;
        for (int j = 0; j < MAX_BLOCKS; j++) {
            files[i].blocks[j] = -1;
        }
    }

    // Initialize the block bitmap
    for (int i = 0; i < MAX_BLOCKS; i++) {
        block_bitmap[i] = 0;
    }
}

// Create a new file
int create_file(char *name, int size) {
    // Check if the file already exists
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return -1;
        }
    }

    // Find a free file entry
    int file_index = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strlen(files[i].name) == 0) {
            file_index = i;
            break;
        }
    }

    // Check if there is a free file entry
    if (file_index == -1) {
        return -1;
    }

    // Allocate blocks for the file
    int blocks_needed = (size + 511) / 512;
    int blocks_allocated = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (block_bitmap[i] == 0) {
            files[file_index].blocks[blocks_allocated] = i;
            block_bitmap[i] = 1;
            blocks_allocated++;
        }

        // Check if all blocks have been allocated
        if (blocks_allocated == blocks_needed) {
            break;
        }
    }

    // Check if all blocks have been allocated
    if (blocks_allocated != blocks_needed) {
        return -1;
    }

    // Initialize the file
    strcpy(files[file_index].name, name);
    files[file_index].size = size;

    return 0;
}

// Delete a file
int delete_file(char *name) {
    // Find the file
    int file_index = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            file_index = i;
            break;
        }
    }

    // Check if the file exists
    if (file_index == -1) {
        return -1;
    }

    // Free the blocks allocated to the file
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (files[file_index].blocks[i] != -1) {
            block_bitmap[files[file_index].blocks[i]] = 0;
        }
    }

    // Initialize the file
    strcpy(files[file_index].name, "");
    files[file_index].size = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        files[file_index].blocks[i] = -1;
    }

    return 0;
}

// Read a file
int read_file(char *name, char *buffer) {
    // Find the file
    int file_index = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            file_index = i;
            break;
        }
    }

    // Check if the file exists
    if (file_index == -1) {
        return -1;
    }

    // Read the file
    int bytes_read = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (files[file_index].blocks[i] != -1) {
            // Read the block
            FILE *fp = fopen("blocks.bin", "rb");
            fseek(fp, files[file_index].blocks[i] * 512, SEEK_SET);
            fread(buffer + bytes_read, 512, 1, fp);
            fclose(fp);

            // Increment the bytes read
            bytes_read += 512;
        }
    }

    return bytes_read;
}

// Write a file
int write_file(char *name, char *buffer, int size) {
    // Find the file
    int file_index = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            file_index = i;
            break;
        }
    }

    // Check if the file exists
    if (file_index == -1) {
        return -1;
    }

    // Write the file
    int bytes_written = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (files[file_index].blocks[i] != -1) {
            // Write the block
            FILE *fp = fopen("blocks.bin", "rb+");
            fseek(fp, files[file_index].blocks[i] * 512, SEEK_SET);
            fwrite(buffer + bytes_written, 512, 1, fp);
            fclose(fp);

            // Increment the bytes written
            bytes_written += 512;
        }
    }

    return bytes_written;
}

// List the files
void list_files() {
    for (int i = 0; i < MAX_FILES; i++) {
        if (strlen(files[i].name) != 0) {
            printf("%s\n", files[i].name);
        }
    }
}

// Main function
int main() {
    // Initialize the file system
    init_fs();

    // Create a new file
    if (create_file("file1.txt", 1024) == 0) {
        printf("File created successfully.\n");
    } else {
        printf("Error creating file.\n");
    }

    // Delete the file
    if (delete_file("file1.txt") == 0) {
        printf("File deleted successfully.\n");
    } else {
        printf("Error deleting file.\n");
    }

    // List the files
    printf("Files:\n");
    list_files();

    return 0;
}