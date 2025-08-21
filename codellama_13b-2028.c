//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: single-threaded
// File system simulation example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a file system
struct file_system {
    int num_files;
    int num_dirs;
    char* file_names[100];
    char* dir_names[100];
};

// Function to create a new file
void create_file(struct file_system* fs, char* file_name) {
    // Check if file already exists
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->file_names[i], file_name) == 0) {
            printf("File already exists\n");
            return;
        }
    }
    // Add file name to file system
    fs->file_names[fs->num_files] = file_name;
    fs->num_files++;
}

// Function to create a new directory
void create_dir(struct file_system* fs, char* dir_name) {
    // Check if directory already exists
    for (int i = 0; i < fs->num_dirs; i++) {
        if (strcmp(fs->dir_names[i], dir_name) == 0) {
            printf("Directory already exists\n");
            return;
        }
    }
    // Add directory name to file system
    fs->dir_names[fs->num_dirs] = dir_name;
    fs->num_dirs++;
}

// Function to delete a file
void delete_file(struct file_system* fs, char* file_name) {
    // Check if file exists
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->file_names[i], file_name) == 0) {
            // Remove file name from file system
            fs->file_names[i] = fs->file_names[fs->num_files - 1];
            fs->num_files--;
            return;
        }
    }
    printf("File not found\n");
}

// Function to delete a directory
void delete_dir(struct file_system* fs, char* dir_name) {
    // Check if directory exists
    for (int i = 0; i < fs->num_dirs; i++) {
        if (strcmp(fs->dir_names[i], dir_name) == 0) {
            // Remove directory name from file system
            fs->dir_names[i] = fs->dir_names[fs->num_dirs - 1];
            fs->num_dirs--;
            return;
        }
    }
    printf("Directory not found\n");
}

// Function to list all files in a directory
void list_files(struct file_system* fs, char* dir_name) {
    // Check if directory exists
    for (int i = 0; i < fs->num_dirs; i++) {
        if (strcmp(fs->dir_names[i], dir_name) == 0) {
            // List all files in directory
            for (int j = 0; j < fs->num_files; j++) {
                if (strcmp(fs->file_names[j], dir_name) == 0) {
                    printf("%s\n", fs->file_names[j]);
                }
            }
            return;
        }
    }
    printf("Directory not found\n");
}

// Function to list all directories in a directory
void list_dirs(struct file_system* fs, char* dir_name) {
    // Check if directory exists
    for (int i = 0; i < fs->num_dirs; i++) {
        if (strcmp(fs->dir_names[i], dir_name) == 0) {
            // List all directories in directory
            for (int j = 0; j < fs->num_dirs; j++) {
                if (strcmp(fs->dir_names[j], dir_name) == 0) {
                    printf("%s\n", fs->dir_names[j]);
                }
            }
            return;
        }
    }
    printf("Directory not found\n");
}

int main() {
    // Create a new file system
    struct file_system fs;
    fs.num_files = 0;
    fs.num_dirs = 0;

    // Create a new file
    char* file_name = "test.txt";
    create_file(&fs, file_name);

    // Create a new directory
    char* dir_name = "dir1";
    create_dir(&fs, dir_name);

    // List all files in a directory
    list_files(&fs, dir_name);

    // List all directories in a directory
    list_dirs(&fs, dir_name);

    // Delete a file
    delete_file(&fs, file_name);

    // Delete a directory
    delete_dir(&fs, dir_name);

    return 0;
}