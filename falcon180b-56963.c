//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 100

// File structure
typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char content[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct {
    char name[MAX_FILE_NAME];
    File files[MAX_FILES];
    int num_files;
} Directory;

// Initialize a directory
void init_dir(Directory *dir) {
    dir->num_files = 0;
    strcpy(dir->name, "root");
}

// Create a file
void create_file(Directory *dir, char *name, int size, char *content) {
    File *file = &dir->files[dir->num_files];
    strcpy(file->name, name);
    file->size = size;
    strncpy(file->content, content, MAX_FILE_SIZE);
    dir->num_files++;
}

// List files in a directory
void list_files(Directory *dir) {
    printf("Files in %s:\n", dir->name);
    for (int i = 0; i < dir->num_files; i++) {
        File *file = &dir->files[i];
        printf("%s (%d bytes)\n", file->name, file->size);
    }
}

// Main function
int main() {
    Directory root;
    init_dir(&root);

    create_file(&root, "file1.txt", 10, "Hello, world!");
    create_file(&root, "file2.txt", 20, "Lorem ipsum dolor sit amet.");

    list_files(&root);

    return 0;
}