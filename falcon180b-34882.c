//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system structure
typedef struct {
    char name[20];
    int size;
    char content[100];
} File;

// Directory structure
typedef struct {
    char name[20];
    File files[10];
    int num_files;
} Directory;

// Initialize a directory
void init_directory(Directory* dir) {
    strcpy(dir->name, "root");
    dir->num_files = 0;
}

// Create a new file in the directory
void create_file(Directory* dir, char* name, int size, char* content) {
    File* file = &dir->files[dir->num_files];
    strcpy(file->name, name);
    file->size = size;
    strcpy(file->content, content);
    dir->num_files++;
}

// List all files in the directory
void list_files(Directory* dir) {
    printf("Directory: %s\n", dir->name);
    for (int i = 0; i < dir->num_files; i++) {
        printf("File: %s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

// Read the content of a file
void read_file(Directory* dir, char* name) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("Content of file '%s':\n%s\n", name, dir->files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

// Write to a file
void write_file(Directory* dir, char* name, char* content) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            strcpy(dir->files[i].content, content);
            printf("File '%s' updated.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

// Delete a file
void delete_file(Directory* dir, char* name) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            for (int j = i; j < dir->num_files - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->num_files--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

// Main function
int main() {
    // Initialize the root directory
    Directory root;
    init_directory(&root);

    // Example usage
    create_file(&root, "example.txt", 10, "Hello, world!");
    list_files(&root);
    read_file(&root, "example.txt");
    write_file(&root, "example.txt", "Hello, C programming!");
    delete_file(&root, "example.txt");

    return 0;
}