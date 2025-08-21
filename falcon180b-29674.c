//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

// File structure
typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char content[1000];
    int size;
} File;

// Directory structure
typedef struct {
    int num_files;
    File files[MAX_FILES];
} Directory;

// Create a new file
void create_file(Directory *dir, char *filename, char *content) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].filename, filename) == 0) {
            printf("File already exists!\n");
            return;
        }
    }
    strcpy(dir->files[dir->num_files].filename, filename);
    strcpy(dir->files[dir->num_files].content, content);
    dir->files[dir->num_files].size = strlen(dir->files[dir->num_files].content);
    dir->num_files++;
}

// List all files in a directory
void list_files(Directory *dir) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].filename, dir->files[i].size);
    }
}

// Read the content of a file
void read_file(Directory *dir, char *filename) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].filename, filename) == 0) {
            printf("%s", dir->files[i].content);
            return;
        }
    }
    printf("File not found!\n");
}

// Main function
int main() {
    Directory dir;
    dir.num_files = 0;

    // Create some files
    create_file(&dir, "file1.txt", "Hello world!");
    create_file(&dir, "file2.txt", "This is a test.");

    // List all files
    list_files(&dir);

    // Read the content of a file
    read_file(&dir, "file1.txt");

    return 0;
}