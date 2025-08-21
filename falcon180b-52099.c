//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

// File structure
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct {
    File files[MAX_FILES];
    int num_files;
} Directory;

// Create a new directory
Directory* create_directory() {
    Directory* dir = (Directory*)malloc(sizeof(Directory));
    dir->num_files = 0;
    return dir;
}

// Create a new file in the directory
void create_file(Directory* dir, char* name, int size, char* content) {
    File* file = (File*)malloc(sizeof(File));
    strcpy(file->name, name);
    file->size = size;
    strcpy(file->content, content);
    dir->files[dir->num_files++] = *file;
}

// List all files in the directory
void list_files(Directory* dir) {
    printf("Files:\n");
    for (int i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

// Read the content of a file
void read_file(Directory* dir, char* name) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("%s:\n%s\n", name, dir->files[i].content);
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
            return;
        }
    }
    printf("File not found.\n");
}

// Delete a file
void delete_file(Directory* dir, char* name) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            dir->num_files--;
            for (int j = i; j < dir->num_files; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            return;
        }
    }
    printf("File not found.\n");
}

// Main function
int main() {
    // Create a new directory
    Directory* dir = create_directory();

    // Create some files
    create_file(dir, "file1.txt", 10, "Hello, world!");
    create_file(dir, "file2.txt", 20, "Lorem ipsum dolor sit amet.");

    // List all files
    list_files(dir);

    // Read a file
    read_file(dir, "file1.txt");

    // Write to a file
    write_file(dir, "file1.txt", "New content.");

    // List all files
    list_files(dir);

    // Delete a file
    delete_file(dir, "file2.txt");

    // List all files
    list_files(dir);

    // Free memory
    for (int i = 0; i < dir->num_files; i++) {
        free(dir->files[i].content);
    }
    free(dir);

    return 0;
}