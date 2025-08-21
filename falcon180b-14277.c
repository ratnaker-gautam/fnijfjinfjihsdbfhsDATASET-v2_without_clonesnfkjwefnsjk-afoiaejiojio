//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 100000

// File structure
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct {
    File files[MAX_FILES];
    int num_files;
} Directory;

// Create a new file with the given name and size
File* create_file(char* name, int size) {
    File* file = (File*)malloc(sizeof(File));
    strcpy(file->name, name);
    file->size = size;
    return file;
}

// Create a new directory
Directory* create_directory() {
    Directory* dir = (Directory*)malloc(sizeof(Directory));
    dir->num_files = 0;
    return dir;
}

// Add a file to the directory
void add_file(Directory* dir, File* file) {
    dir->files[dir->num_files++] = *file;
}

// List the contents of a directory
void list_directory(Directory* dir) {
    printf("Directory:\n");
    for (int i = 0; i < dir->num_files; i++) {
        File* file = &dir->files[i];
        printf(" - %s (%d bytes)\n", file->name, file->size);
    }
}

// Main function
int main() {
    // Create a new directory
    Directory* root_dir = create_directory();

    // Create some files and add them to the root directory
    File* file1 = create_file("file1.txt", 10);
    File* file2 = create_file("file2.txt", 20);
    add_file(root_dir, file1);
    add_file(root_dir, file2);

    // List the contents of the root directory
    list_directory(root_dir);

    return 0;
}