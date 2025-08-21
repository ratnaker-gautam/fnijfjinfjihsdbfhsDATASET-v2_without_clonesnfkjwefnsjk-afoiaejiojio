//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file name
#define MAX_FILE_NAME_SIZE 256

// Define the maximum number of files that can be stored in the file system
#define MAX_FILES 10

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the structure of a file
typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char data[MAX_FILE_SIZE];
    int size;
} File;

// Define the structure of the file system
typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

// Create a new file system
FileSystem *create_file_system() {
    FileSystem *fs = malloc(sizeof(FileSystem));
    fs->num_files = 0;
    return fs;
}

// Destroy a file system
void destroy_file_system(FileSystem *fs) {
    free(fs);
}

// Add a file to the file system
int add_file(FileSystem *fs, char *name, char *data, int size) {
    if (fs->num_files >= MAX_FILES) {
        return -1;
    }

    strcpy(fs->files[fs->num_files].name, name);
    strcpy(fs->files[fs->num_files].data, data);
    fs->files[fs->num_files].size = size;
    fs->num_files++;

    return 0;
}

// Get a file from the file system
File *get_file(FileSystem *fs, char *name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            return &fs->files[i];
        }
    }

    return NULL;
}

// Delete a file from the file system
int delete_file(FileSystem *fs, char *name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i + 1; j < fs->num_files; j++) {
                fs->files[j - 1] = fs->files[j];
            }

            fs->num_files--;

            return 0;
        }
    }

    return -1;
}

// List the files in the file system
void list_files(FileSystem *fs) {
    for (int i = 0; i < fs->num_files; i++) {
        printf("%s\n", fs->files[i].name);
    }
}

// Print the contents of a file
void print_file(File *file) {
    printf("%.*s\n", file->size, file->data);
}

// Main function
int main() {
    // Create a new file system
    FileSystem *fs = create_file_system();

    // Add some files to the file system
    add_file(fs, "file1.txt", "This is file 1.", 13);
    add_file(fs, "file2.txt", "This is file 2.", 13);
    add_file(fs, "file3.txt", "This is file 3.", 13);

    // List the files in the file system
    list_files(fs);

    // Get a file from the file system
    File *file = get_file(fs, "file2.txt");

    // Print the contents of the file
    print_file(file);

    // Delete a file from the file system
    delete_file(fs, "file3.txt");

    // List the files in the file system
    list_files(fs);

    // Destroy the file system
    destroy_file_system(fs);

    return 0;
}