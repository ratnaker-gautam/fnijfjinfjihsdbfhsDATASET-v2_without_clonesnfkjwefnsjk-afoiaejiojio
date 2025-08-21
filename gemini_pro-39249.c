//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 100
#define BLOCK_SIZE 1024

// File system data structures
typedef struct {
    char name[64];        // File name
    int size;            // File size in bytes
    int blocks[MAX_BLOCKS];  // Array of block numbers
} File;

typedef struct {
    int free[MAX_BLOCKS]; // Array of free block numbers
    int num_free;         // Number of free blocks
} FreeSpace;

// File system operations
void create_file(File *files, FreeSpace *free_space, char *name, int size);
void delete_file(File *files, FreeSpace *free_space, char *name);
void read_file(File *files, char *name);
void write_file(File *files, FreeSpace *free_space, char *name, char *data);
void list_files(File *files);

// Helper functions
int find_free_block(FreeSpace *free_space);
void mark_block_free(FreeSpace *free_space, int block_num);
void mark_block_used(FreeSpace *free_space, int block_num);
int find_file_by_name(File *files, char *name);

// Main function
int main() {
    // Initialize file system data structures
    File files[MAX_BLOCKS];
    for (int i = 0; i < MAX_BLOCKS; i++) {
        files[i].name[0] = '\0';
        files[i].size = 0;
        for (int j = 0; j < MAX_BLOCKS; j++) {
            files[i].blocks[j] = -1;
        }
    }

    FreeSpace free_space;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        free_space.free[i] = i;
    }
    free_space.num_free = MAX_BLOCKS;

    // File system operations
    create_file(files, &free_space, "file1.txt", 1024);
    write_file(files, &free_space, "file1.txt", "Hello world!");
    read_file(files, "file1.txt");
    list_files(files);
    delete_file(files, &free_space, "file1.txt");

    return 0;
}

// File system operations
void create_file(File *files, FreeSpace *free_space, char *name, int size) {
    // Find a free block
    int block_num = find_free_block(free_space);
    if (block_num == -1) {
        printf("Error: No free blocks available\n");
        return;
    }

    // Create a new file
    int file_index = find_file_by_name(files, name);
    if (file_index != -1) {
        printf("Error: File already exists\n");
        return;
    }

    strcpy(files[file_index].name, name);
    files[file_index].size = size;
    files[file_index].blocks[0] = block_num;

    // Mark the block as used
    mark_block_used(free_space, block_num);
}

void delete_file(File *files, FreeSpace *free_space, char *name) {
    // Find the file by name
    int file_index = find_file_by_name(files, name);
    if (file_index == -1) {
        printf("Error: File does not exist\n");
        return;
    }

    // Free the file's blocks
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (files[file_index].blocks[i] != -1) {
            mark_block_free(free_space, files[file_index].blocks[i]);
        }
    }

    // Delete the file
    files[file_index].name[0] = '\0';
    files[file_index].size = 0;
}

void read_file(File *files, char *name) {
    // Find the file by name
    int file_index = find_file_by_name(files, name);
    if (file_index == -1) {
        printf("Error: File does not exist\n");
        return;
    }

    // Read the file's contents
    char buffer[BLOCK_SIZE];
    for (int i = 0; i < files[file_index].size; i += BLOCK_SIZE) {
        // Read the next block
        int block_num = files[file_index].blocks[i / BLOCK_SIZE];
        FILE *fp = fopen("disk.bin", "rb");
        fseek(fp, block_num * BLOCK_SIZE, SEEK_SET);
        fread(buffer, BLOCK_SIZE, 1, fp);
        fclose(fp);

        // Print the block's contents
        printf("%s", buffer);
    }
}

void write_file(File *files, FreeSpace *free_space, char *name, char *data) {
    // Find the file by name
    int file_index = find_file_by_name(files, name);
    if (file_index == -1) {
        printf("Error: File does not exist\n");
        return;
    }

    // Write the file's contents
    int data_size = strlen(data);
    int num_blocks = (data_size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    for (int i = 0; i < num_blocks; i++) {
        // Find a free block
        int block_num = find_free_block(free_space);
        if (block_num == -1) {
            printf("Error: No free blocks available\n");
            return;
        }

        // Write the next block
        FILE *fp = fopen("disk.bin", "wb");
        fseek(fp, block_num * BLOCK_SIZE, SEEK_SET);
        fwrite(data + i * BLOCK_SIZE, BLOCK_SIZE, 1, fp);
        fclose(fp);

        // Mark the block as used
        mark_block_used(free_space, block_num);

        // Update the file's blocks
        files[file_index].blocks[i] = block_num;
    }

    // Update the file's size
    files[file_index].size = data_size;
}

void list_files(File *files) {
    // Print the list of files
    printf("Files:\n");
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (files[i].name[0] != '\0') {
            printf("  %s\n", files[i].name);
        }
    }
}

// Helper functions
int find_free_block(FreeSpace *free_space) {
    // Find the first free block
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (free_space->free[i] != -1) {
            return free_space->free[i];
        }
    }

    // No free blocks available
    return -1;
}

void mark_block_free(FreeSpace *free_space, int block_num) {
    // Add the block to the list of free blocks
    free_space->free[free_space->num_free] = block_num;
    free_space->num_free++;
}

void mark_block_used(FreeSpace *free_space, int block_num) {
    // Remove the block from the list of free blocks
    for (int i = 0; i < free_space->num_free; i++) {
        if (free_space->free[i] == block_num) {
            free_space->free[i] = free_space->free[free_space->num_free - 1];
            free_space->num_free--;
            break;
        }
    }
}

int find_file_by_name(File *files, char *name) {
    // Find the file by name
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return i;
        }
    }

    // File not found
    return -1;
}