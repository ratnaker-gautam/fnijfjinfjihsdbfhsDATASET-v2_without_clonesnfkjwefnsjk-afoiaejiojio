//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files that can be stored in the file system
#define MAX_FILES 100

// Define the structure of a file
typedef struct {
    char name[20];
    int size;
} File;

// Define the structure of a directory
typedef struct {
    char name[20];
    int num_files;
    File files[MAX_FILES];
} Directory;

// Function to initialize a directory
void init_directory(Directory *dir) {
    strcpy(dir->name, "");
    dir->num_files = 0;
}

// Function to create a new file
void create_file(Directory *dir, char *name, int size) {
    if (dir->num_files >= MAX_FILES) {
        printf("Error: Directory is full.\n");
        return;
    }

    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(dir->files[dir->num_files].name, name);
    dir->files[dir->num_files].size = size;
    dir->num_files++;
}

// Function to delete a file
void delete_file(Directory *dir, char *name) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            dir->files[i] = dir->files[dir->num_files - 1];
            dir->num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

// Function to display the contents of a directory
void display_directory(Directory *dir) {
    printf("Directory: %s\n", dir->name);
    printf("Number of files: %d\n", dir->num_files);

    for (int i = 0; i < dir->num_files; i++) {
        printf("File %d:\n", i + 1);
        printf("Name: %s\n", dir->files[i].name);
        printf("Size: %d bytes\n\n", dir->files[i].size);
    }
}

int main() {
    Directory dir1;
    init_directory(&dir1);

    create_file(&dir1, "file1.txt", 100);
    create_file(&dir1, "file2.txt", 200);
    create_file(&dir1, "file3.txt", 300);

    display_directory(&dir1);

    delete_file(&dir1, "file2.txt");

    display_directory(&dir1);

    return 0;
}