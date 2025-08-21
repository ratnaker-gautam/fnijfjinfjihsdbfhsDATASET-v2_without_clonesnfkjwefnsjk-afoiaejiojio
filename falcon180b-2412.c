//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files in the system
#define MAX_FILES 100

// Define the structure of a file
typedef struct {
    char name[100];
    int size;
    char content[1000];
} File;

// Define the structure of a directory
typedef struct {
    char name[100];
    File files[MAX_FILES];
    int num_files;
} Directory;

// Initialize an empty directory
void init_directory(Directory* dir) {
    strcpy(dir->name, "root");
    dir->num_files = 0;
}

// Create a new file in the directory
void create_file(Directory* dir, char* name, int size, char* content) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("Error: file already exists.\n");
            return;
        }
    }

    strcpy(dir->files[dir->num_files].name, name);
    dir->files[dir->num_files].size = size;
    strcpy(dir->files[dir->num_files].content, content);

    dir->num_files++;
}

// Print the content of a file
void print_file(File* file) {
    printf("File: %s\n", file->name);
    printf("Size: %d bytes\n", file->size);
    printf("Content:\n%s\n", file->content);
}

// List all files in the directory
void list_files(Directory* dir) {
    printf("Directory: %s\n", dir->name);

    for (int i = 0; i < dir->num_files; i++) {
        print_file(&dir->files[i]);
    }
}

// Main function
int main() {
    Directory root;
    init_directory(&root);

    create_file(&root, "hello.txt", 13, "Hello, world!");
    create_file(&root, "bye.txt", 6, "Goodbye!");

    list_files(&root);

    return 0;
}