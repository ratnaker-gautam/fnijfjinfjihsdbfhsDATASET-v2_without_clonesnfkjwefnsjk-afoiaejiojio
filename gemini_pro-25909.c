//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The size of the file system
#define FS_SIZE 1024

// The number of files in the file system
#define NUM_FILES 10

// The maximum size of a file
#define MAX_FILE_SIZE 1024

// The file system
char fs[FS_SIZE];

// The file directory
struct file_directory {
    char name[32];
    int size;
    int start;
};

// The file directory
struct file_directory files[NUM_FILES];

// The current directory
char cwd[32];

// Initialize the file system
void init_fs() {
    memset(fs, 0, FS_SIZE);
    memset(files, 0, sizeof(files));
    strcpy(cwd, "/");
}

// Create a file
void create_file(char *name, int size) {
    // Find an empty spot in the file system
    int start = -1;
    for (int i = 0; i < FS_SIZE; i++) {
        if (fs[i] == 0) {
            start = i;
            break;
        }
    }

    // If there is no empty spot, return an error
    if (start == -1) {
        printf("Error: no space left on file system\n");
        return;
    }

    // Create the file
    struct file_directory file;
    strcpy(file.name, name);
    file.size = size;
    file.start = start;

    // Add the file to the file directory
    for (int i = 0; i < NUM_FILES; i++) {
        if (files[i].name[0] == 0) {
            files[i] = file;
            break;
        }
    }

    // Write the file to the file system
    for (int i = 0; i < size; i++) {
        fs[start + i] = 'a';
    }
}

// Delete a file
void delete_file(char *name) {
    // Find the file in the file directory
    int index = -1;
    for (int i = 0; i < NUM_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the file is not found, return an error
    if (index == -1) {
        printf("Error: file not found\n");
        return;
    }

    // Delete the file from the file directory
    memset(&files[index], 0, sizeof(struct file_directory));

    // Delete the file from the file system
    for (int i = 0; i < files[index].size; i++) {
        fs[files[index].start + i] = 0;
    }
}

// List the files in the current directory
void list_files() {
    printf("Files in %s:\n", cwd);
    for (int i = 0; i < NUM_FILES; i++) {
        if (files[i].name[0] != 0) {
            printf("    %s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

// Change the current directory
void change_directory(char *name) {
    if (strcmp(name, "..") == 0) {
        // Move up one directory
        char *last_slash = strrchr(cwd, '/');
        if (last_slash == cwd) {
            // We are already at the root directory
            return;
        }
        *last_slash = 0;
    } else {
        // Move down one directory
        strcat(cwd, "/");
        strcat(cwd, name);
    }
}

// The main function
int main() {
    // Initialize the file system
    init_fs();

    // Create some files
    create_file("file1.txt", 10);
    create_file("file2.txt", 20);
    create_file("file3.txt", 30);

    // List the files in the current directory
    list_files();

    // Change the current directory
    change_directory("dir1");

    // Create some files in the new directory
    create_file("file4.txt", 40);
    create_file("file5.txt", 50);

    // List the files in the new directory
    list_files();

    // Change the current directory
    change_directory("..");

    // Delete a file
    delete_file("file2.txt");

    // List the files in the current directory
    list_files();

    return 0;
}