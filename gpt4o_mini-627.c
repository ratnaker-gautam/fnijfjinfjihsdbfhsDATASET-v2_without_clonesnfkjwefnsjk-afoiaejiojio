//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LEN 30
#define BLOCK_SIZE 512
#define DISK_SIZE (BLOCK_SIZE * 10) // Total disk size simulating 10 blocks

typedef struct {
    char name[FILENAME_LEN];
    int size;
    int start_block;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
    int free_blocks[10]; // Indicates which blocks are free
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < 10; i++) {
        fs->free_blocks[i] = 1; // 1 indicates free
    }
}

int allocate_blocks(FileSystem *fs, int size) {
    int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE; // Round up
    int start_block = -1;

    for (int i = 0; i < 10; i++) {
        if (fs->free_blocks[i] == 1) {
            if (start_block == -1) {
                start_block = i; // start of contiguous free block
            }
            if (i - start_block + 1 == blocks_needed) {
                // Allocate blocks
                for (int j = start_block; j < start_block + blocks_needed; j++) {
                    fs->free_blocks[j] = 0; // Mark block as used
                }
                return start_block; // Return starting block of allocation
            }
        } else {
            start_block = -1; // Reset on break in free blocks
        }
    }
    return -1; // Allocation failed
}

void deallocate_blocks(FileSystem *fs, int start_block, int size) {
    int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    for (int j = start_block; j < start_block + blocks_needed; j++) {
        fs->free_blocks[j] = 1; // Mark block as free
    }
}

void create_file(FileSystem *fs, const char *name, int size) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system full, cannot create file.\n");
        return;
    }
    int start_block = allocate_blocks(fs, size);
    if (start_block == -1) {
        printf("Not enough space to create file: %s\n", name);
        return;
    }
    strncpy(fs->files[fs->file_count].name, name, FILENAME_LEN - 1);
    fs->files[fs->file_count].name[FILENAME_LEN - 1] = '\0'; // Null-terminate
    fs->files[fs->file_count].size = size;
    fs->files[fs->file_count].start_block = start_block;
    fs->file_count++;
    printf("File created: %s of size %d bytes, starting at block %d\n", name, size, start_block);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            deallocate_blocks(fs, fs->files[i].start_block, fs->files[i].size);
            printf("File deleted: %s\n", name);
            fs->files[i] = fs->files[fs->file_count - 1]; // Move last file into current spot
            fs->file_count--;
            return;
        }
    }
    printf("File not found: %s\n", name);
}

void list_files(FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf("File: %s, Size: %d bytes, Blocks: [%d]\n",
               fs->files[i].name, fs->files[i].size, fs->files[i].start_block);
    }
}

int main() {
    FileSystem fs;
    initialize(&fs);
    
    int choice;
    char filename[FILENAME_LEN];
    int filesize;

    while (1) {
        printf("\nFile System Simulation\n");
        printf("1. Create File\n");
        printf("2. Delete File\n");
        printf("3. List Files\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                scanf("%s", filename);
                printf("Enter file size (in bytes): ");
                scanf("%d", &filesize);
                create_file(&fs, filename, filesize);
                break;
            case 2:
                printf("Enter filename to delete: ");
                scanf("%s", filename);
                delete_file(&fs, filename);
                break;
            case 3:
                list_files(&fs);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice, please select again.\n");
        }
    }

    return 0;
}