//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define BLOCK_SIZE 4096
#define MAX_BLOCKS 1024

typedef struct {
    char name[FILENAME_LENGTH];
    int size;
    int blocks; // Number of blocks occupied by the file
    int block_indices[MAX_BLOCKS]; // Block indices occupied by the file
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
    char storage[MAX_BLOCKS][BLOCK_SIZE]; // Simulated disk storage
} FileSystem;

void initialize(FileSystem* fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        memset(fs->storage[i], 0, BLOCK_SIZE);
    }
}

int find_free_block(FileSystem* fs) {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (fs->storage[i][0] == 0) // Check if the block is free
            return i;
    }
    return -1; // No free blocks available
}

void create_file(FileSystem* fs, const char* name, int size) {
    if (fs->file_count >= MAX_FILES) {
        printf("File limit reached. Cannot create more files.\n");
        return;
    }

    if (size <= 0 || size > BLOCK_SIZE * MAX_BLOCKS) {
        printf("Invalid file size.\n");
        return;
    }

    File* new_file = &fs->files[fs->file_count];
    strncpy(new_file->name, name, FILENAME_LENGTH);
    new_file->size = size;

    int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE; // Round up
    new_file->blocks = blocks_needed;

    for (int i = 0; i < blocks_needed; i++) {
        int block_index = find_free_block(fs);
        if (block_index == -1) {
            printf("Not enough space to create file: %s\n", name);
            return;
        }
        new_file->block_indices[i] = block_index;
        memset(fs->storage[block_index], 1, BLOCK_SIZE); // Simulate storing data
    }

    fs->file_count++;
    printf("File '%s' created with size %d bytes, occupying %d blocks.\n",
           name, size, blocks_needed);
}

void delete_file(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = 0; j < fs->files[i].blocks; j++) {
                fs->storage[fs->files[i].block_indices[j]][0] = 0; // Free the block
            }
            // Shift files down
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void display_files(FileSystem* fs) {
    printf("Current files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("File: %s | Size: %d bytes | Blocks: %d\n",
               fs->files[i].name, fs->files[i].size, fs->files[i].blocks);
    }
}

void simulate_file_system() {
    FileSystem fs;
    initialize(&fs);

    create_file(&fs, "file1.txt", 10000);
    create_file(&fs, "file2.txt", 20000);
    create_file(&fs, "file3.txt", 3000);

    display_files(&fs);

    delete_file(&fs, "file2.txt");
    display_files(&fs);

    create_file(&fs, "file4.txt", 5000);
    display_files(&fs);
    
    delete_file(&fs, "file1.txt");
    display_files(&fs);
    
    delete_file(&fs, "file3.txt");
    delete_file(&fs, "file4.txt");
    display_files(&fs);
}

int main() {
    simulate_file_system();
    return 0;
}