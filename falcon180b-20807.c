//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

// Structure to represent a file
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

// Structure to represent the file system
typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

// Function to initialize the file system
void init_file_system(FileSystem* fs) {
    fs->num_files = 0;
}

// Function to create a new file
void create_file(FileSystem* fs, char* name, int size) {
    if (fs->num_files >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    strcpy(fs->files[fs->num_files].name, name);
    fs->files[fs->num_files].size = size;
    fs->files[fs->num_files].is_deleted = 0;

    fs->num_files++;
}

// Function to delete a file
void delete_file(FileSystem* fs, char* name) {
    int i;

    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0 &&!fs->files[i].is_deleted) {
            fs->files[i].is_deleted = 1;
            break;
        }
    }
}

// Function to list all files in the file system
void list_files(FileSystem* fs) {
    int i;

    for (i = 0; i < fs->num_files; i++) {
        if (!fs->files[i].is_deleted) {
            printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    create_file(&fs, "test.txt", 10);
    create_file(&fs, "hello.txt", 7);
    list_files(&fs);

    delete_file(&fs, "test.txt");
    list_files(&fs);

    return 0;
}