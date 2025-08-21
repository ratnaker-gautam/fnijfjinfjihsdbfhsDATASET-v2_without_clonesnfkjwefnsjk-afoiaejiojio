//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FILES 100
#define FILENAME_SIZE 50
#define BLOCK_SIZE 4096
#define DISK_SIZE (BLOCK_SIZE * 100)

typedef struct {
    char name[FILENAME_SIZE];
    int size;
    int start_block;
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int free_blocks[100];
    int total_files;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->total_files = 0;

    for (int i = 0; i < 100; i++) {
        fs->free_blocks[i] = 1;  // 1 means free
    }
}

int allocate_blocks(FileSystem *fs, int num_blocks) {
    for (int i = 0; i < 100; i++) {
        if (fs->free_blocks[i] == 1) { // Check if the block is free
            int found = 1;
            for (int j = 0; j < num_blocks; j++) {
                if (i + j >= 100 || fs->free_blocks[i + j] == 0) {
                    found = 0;
                    break;
                }
            }
            if (found) {
                for (int j = 0; j < num_blocks; j++) {
                    fs->free_blocks[i + j] = 0; // Mark as used
                }
                return i; // Return start block
            }
        }
    }
    return -1; // Not enough space
}

void free_blocks(FileSystem *fs, int start_block, int num_blocks) {
    for (int j = 0; j < num_blocks; j++) {
        fs->free_blocks[start_block + j] = 1; // Mark as free
    }
}

void create_file(FileSystem *fs, const char *name, int size) {
    if (fs->total_files >= MAX_FILES) {
        printf("File system is full!\n");
        return;
    }

    int num_blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE; // Calculate required blocks
    int start_block = allocate_blocks(fs, num_blocks);

    if (start_block == -1) {
        printf("Not enough space to allocate file '%s'\n", name);
        return;
    }

    File new_file;
    strncpy(new_file.name, name, FILENAME_SIZE);
    new_file.size = size;
    new_file.start_block = start_block;
    new_file.is_used = 1;
    
    fs->files[fs->total_files] = new_file;
    fs->total_files++;
    printf("File '%s' created. Size: %d bytes, Start Block: %d\n", name, size, start_block);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->total_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            free_blocks(fs, fs->files[i].start_block, (fs->files[i].size + BLOCK_SIZE - 1) / BLOCK_SIZE);
            fs->files[i] = fs->files[fs->total_files - 1]; // Replace with last file
            fs->total_files--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void list_files(FileSystem *fs) {
    printf("Listing Files:\n");
    for (int i = 0; i < fs->total_files; i++) {
        printf("  Name: %-20s Size: %-10d Start Block: %-5d\n",
                fs->files[i].name, fs->files[i].size, fs->files[i].start_block);
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    create_file(&fs, "file1.txt", 5000);
    create_file(&fs, "file2.txt", 7000);
    create_file(&fs, "file3.txt", 1000);
    
    list_files(&fs);

    delete_file(&fs, "file2.txt");
    list_files(&fs);

    create_file(&fs, "file4.txt", 2000);
    create_file(&fs, "file5.txt", 13000); // Should fail due to space

    list_files(&fs);

    return 0;
}