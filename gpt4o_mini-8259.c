//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50

typedef struct {
    char name[MAX_FILENAME];
    int size; // in bytes
    int is_directory; // 1 for directory, 0 for file
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} Directory;

// Function to create a file in the directory
void create_file(Directory *dir, const char *name, int size, int is_directory) {
    if (dir->count < MAX_FILES) {
        strcpy(dir->files[dir->count].name, name);
        dir->files[dir->count].size = size;
        dir->files[dir->count].is_directory = is_directory;
        dir->count++;
        printf("Created: %s (Size: %d bytes, Type: %s)\n", name, size, is_directory ? "Directory" : "File");
    } else {
        printf("Cannot create more files, directory is full.\n");
    }
}

// Function to list all files and directories in the directory
void list_files(Directory dir) {
    printf("Listing files in directory:\n");
    for (int i = 0; i < dir.count; i++) {
        printf(" - %s (Size: %d bytes, Type: %s)\n", dir.files[i].name, dir.files[i].size, 
            dir.files[i].is_directory ? "Directory" : "File");
    }
    printf("Total files: %d\n", dir.count);
}

// Function to delete a file or directory by name
void delete_file(Directory *dir, const char *name) {
    int found = 0;
    for (int i = 0; i < dir->count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("Deleting: %s (Size: %d bytes, Type: %s)\n", 
                dir->files[i].name, dir->files[i].size, 
                dir->files[i].is_directory ? "Directory" : "File");
            found = 1;
            // Shift files left to remove the deleted file
            for (int j = i; j < dir->count - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->count--;
            break;
        }
    }
    if (!found) {
        printf("File/Directory not found: %s\n", name);
    }
}

// Function to calculate statistics for files in the directory
void file_statistics(Directory dir) {
    int total_size = 0;
    int file_count = 0;
    int dir_count = 0;

    for (int i = 0; i < dir.count; i++) {
        total_size += dir.files[i].size;
        if (dir.files[i].is_directory) {
            dir_count++;
        } else {
            file_count++;
        }
    }

    printf("\nStatistics:\n");
    printf("Total Size of Files: %d bytes\n", total_size);
    printf("Number of Files: %d\n", file_count);
    printf("Number of Directories: %d\n", dir_count);
}

int main() {
    Directory myDir = { .count = 0 };

    // Create some files and directories
    create_file(&myDir, "file1.txt", 150, 0);
    create_file(&myDir, "file2.txt", 200, 0);
    create_file(&myDir, "Documents", 0, 1);
    create_file(&myDir, "Images", 0, 1);
    create_file(&myDir, "file3.jpg", 300, 0);

    // List all files and directories
    list_files(myDir);

    // Delete a file
    delete_file(&myDir, "file2.txt");
    
    // List again after deletion
    list_files(myDir);

    // Show statistics
    file_statistics(myDir);

    // Attempt to delete a non-existing file
    delete_file(&myDir, "nonexistent.txt");

    return 0;
}