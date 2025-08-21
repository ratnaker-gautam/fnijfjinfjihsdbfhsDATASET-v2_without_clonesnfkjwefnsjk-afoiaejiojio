//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 20
#define MAX_FILE_SIZE 1000

// File structure
typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char content[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct {
    File files[MAX_FILES];
    int num_files;
} Directory;

// Create a new file
void create_file(Directory* dir, char* name, int size, char* content) {
    if (dir->num_files >= MAX_FILES) {
        printf("Error: Directory is full.\n");
        return;
    }

    File* file = &dir->files[dir->num_files];
    strcpy(file->name, name);
    file->size = size;
    strncpy(file->content, content, MAX_FILE_SIZE);
    dir->num_files++;
}

// Read a file
void read_file(Directory* dir, char* name) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("File content: %s\n", dir->files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

// Delete a file
void delete_file(Directory* dir, char* name) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            memset(&dir->files[i], 0, sizeof(File));
            dir->num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

// List all files in a directory
void list_files(Directory* dir) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    Directory dir;
    memset(&dir, 0, sizeof(Directory));

    create_file(&dir, "test.txt", 10, "Hello, world!");
    create_file(&dir, "test2.txt", 20, "This is a test file.");

    list_files(&dir);

    read_file(&dir, "test.txt");

    delete_file(&dir, "test2.txt");

    list_files(&dir);

    return 0;
}