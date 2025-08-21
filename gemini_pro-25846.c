//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// File system simulation:
// - 1000 blocks of 1024 bytes each
// - 10 directories, each with a maximum of 100 files
// - Files have a maximum size of 1024 bytes

// Directory entry
struct dir_entry {
    char name[256];
    int size;
    int blocks[10];
};

// Directory
struct directory {
    char name[256];
    int num_entries;
    struct dir_entry entries[100];
};

// File system
struct file_system {
    struct directory directories[10];
    int num_blocks;
    int free_blocks[1000];
};

// Initialize the file system
void init_file_system(struct file_system *fs) {
    // Initialize directories
    for (int i = 0; i < 10; i++) {
        strcpy(fs->directories[i].name, "Directory");
        fs->directories[i].num_entries = 0;
    }

    // Initialize blocks
    for (int i = 0; i < 1000; i++) {
        fs->free_blocks[i] = 1;
    }
}

// Create a directory
int create_directory(struct file_system *fs, char *name) {
    // Find an empty directory
    for (int i = 0; i < 10; i++) {
        if (fs->directories[i].num_entries == 0) {
            strcpy(fs->directories[i].name, name);
            return i;
        }
    }

    return -1;
}

// Create a file
int create_file(struct file_system *fs, char *name, int size) {
    // Find an empty file
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 100; j++) {
            if (fs->directories[i].entries[j].size == 0) {
                strcpy(fs->directories[i].entries[j].name, name);
                fs->directories[i].entries[j].size = size;

                // Allocate blocks
                int num_blocks = (size + 1023) / 1024;
                for (int k = 0; k < num_blocks; k++) {
                    int block = -1;

                    // Find a free block
                    for (int l = 0; l < 1000; l++) {
                        if (fs->free_blocks[l] == 1) {
                            block = l;
                            break;
                        }
                    }

                    if (block == -1) {
                        return -1;
                    }

                    fs->directories[i].entries[j].blocks[k] = block;
                    fs->free_blocks[block] = 0;
                }

                return 0;
            }
        }
    }

    return -1;
}

// Delete a file
int delete_file(struct file_system *fs, char *name) {
    // Find the file
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 100; j++) {
            if (strcmp(fs->directories[i].entries[j].name, name) == 0) {
                // Free blocks
                int num_blocks = (fs->directories[i].entries[j].size + 1023) / 1024;
                for (int k = 0; k < num_blocks; k++) {
                    fs->free_blocks[fs->directories[i].entries[j].blocks[k]] = 1;
                }

                // Delete file
                fs->directories[i].entries[j].size = 0;
                strcpy(fs->directories[i].entries[j].name, "");

                return 0;
            }
        }
    }

    return -1;
}

// List the files in a directory
void list_files(struct file_system *fs, char *name) {
    // Find the directory
    for (int i = 0; i < 10; i++) {
        if (strcmp(fs->directories[i].name, name) == 0) {
            // List the files
            for (int j = 0; j < 100; j++) {
                if (fs->directories[i].entries[j].size > 0) {
                    printf("%s\n", fs->directories[i].entries[j].name);
                }
            }

            return;
        }
    }

    printf("Directory not found.\n");
}

// Print the file system
void print_file_system(struct file_system *fs) {
    // Print directories
    for (int i = 0; i < 10; i++) {
        printf("Directory: %s\n", fs->directories[i].name);

        // Print files
        for (int j = 0; j < 100; j++) {
            if (fs->directories[i].entries[j].size > 0) {
                printf("  File: %s, Size: %d bytes\n", fs->directories[i].entries[j].name, fs->directories[i].entries[j].size);
            }
        }
    }

    // Print free blocks
    printf("Free blocks:\n");
    for (int i = 0; i < 1000; i++) {
        if (fs->free_blocks[i] == 1) {
            printf("  Block %d\n", i);
        }
    }
}

int main() {
    // Initialize file system
    struct file_system fs;
    init_file_system(&fs);

    // Create directories
    create_directory(&fs, "Documents");
    create_directory(&fs, "Pictures");
    create_directory(&fs, "Videos");

    // Create files
    create_file(&fs, "file1.txt", 1024);
    create_file(&fs, "file2.txt", 2048);
    create_file(&fs, "file3.txt", 3072);

    // List files
    list_files(&fs, "Documents");

    // Print file system
    print_file_system(&fs);

    return 0;
}