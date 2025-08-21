//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCK_SIZE 1024
#define MAX_NUM_BLOCKS 1024
#define MAX_NUM_FILES 1024

typedef struct {
    char name[128];
    int size;
    int blocks[MAX_NUM_BLOCKS];
} File;

typedef struct {
    int num_free_blocks;
    int free_blocks[MAX_NUM_BLOCKS];
    File files[MAX_NUM_FILES];
    int num_files;
} FileSystem;

FileSystem file_system;

void init_file_system() {
    file_system.num_free_blocks = MAX_NUM_BLOCKS;
    for (int i = 0; i < MAX_NUM_BLOCKS; i++) {
        file_system.free_blocks[i] = i;
    }

    file_system.num_files = 0;
}

int create_file(const char *name, int size) {
    if (file_system.num_files >= MAX_NUM_FILES) {
        return -1;  // Error: Too many files.
    }

    int num_blocks_needed = (size + MAX_BLOCK_SIZE - 1) / MAX_BLOCK_SIZE;
    if (num_blocks_needed > file_system.num_free_blocks) {
        return -1;  // Error: Not enough space.
    }

    File *file = &file_system.files[file_system.num_files++];
    strcpy(file->name, name);
    file->size = size;

    for (int i = 0; i < num_blocks_needed; i++) {
        file->blocks[i] = file_system.free_blocks[file_system.num_free_blocks - 1];
        file_system.free_blocks[file_system.num_free_blocks - 1] = -1;
        file_system.num_free_blocks--;
    }

    return 0;
}

int delete_file(const char *name) {
    for (int i = 0; i < file_system.num_files; i++) {
        File *file = &file_system.files[i];
        if (strcmp(file->name, name) == 0) {
            for (int j = 0; j < file->size; j++) {
                file_system.free_blocks[file_system.num_free_blocks++] = file->blocks[j];
            }

            file_system.num_files--;

            return 0;
        }
    }

    return -1;
}

int main() {
    init_file_system();

    create_file("file1", 1024);
    create_file("file2", 1024);
    create_file("file3", 1024);

    delete_file("file2");

    return 0;
}