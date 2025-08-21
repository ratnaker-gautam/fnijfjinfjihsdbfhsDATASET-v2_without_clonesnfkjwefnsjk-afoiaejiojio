//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_SIZE 1024

// File structure
typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_FILE_SIZE];
    int size;
} File;

// Directory structure
typedef struct {
    File files[MAX_FILES];
    int num_files;
} Directory;

// Initialize directory
void init_dir(Directory* dir) {
    memset(dir, 0, sizeof(Directory));
}

// Create file
void create_file(Directory* dir, const char* name, const char* content, int size) {
    File* file = &dir->files[dir->num_files];
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = size;
    dir->num_files++;
}

// Delete file
void delete_file(Directory* dir, const char* name) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            memmove(&dir->files[i], &dir->files[i + 1], sizeof(File) * (dir->num_files - i - 1));
            dir->num_files--;
            break;
        }
    }
}

// List files
void list_files(Directory* dir) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

// Main function
int main() {
    Directory dir;
    init_dir(&dir);

    create_file(&dir, "file1.txt", "Hello, world!", 13);
    create_file(&dir, "file2.txt", "This is a test.", 16);

    list_files(&dir);

    delete_file(&dir, "file1.txt");

    list_files(&dir);

    return 0;
}