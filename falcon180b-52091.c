//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

// File structure
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    File files[MAX_FILES];
    int num_files;
} Directory;

// Initialize a directory
void init_directory(Directory* dir) {
    dir->name[0] = '\0';
    dir->num_files = 0;
}

// Create a file
void create_file(Directory* dir, const char* file_name, const char* content) {
    if (dir->num_files >= MAX_FILES) {
        printf("Directory is full.\n");
        return;
    }

    int file_size = strlen(content);
    if (file_size > MAX_FILE_SIZE) {
        printf("File is too large.\n");
        return;
    }

    strcpy(dir->files[dir->num_files].name, file_name);
    dir->files[dir->num_files].size = file_size;
    strcpy(dir->files[dir->num_files].content, content);

    dir->num_files++;
}

// List files in a directory
void list_files(Directory* dir) {
    if (dir->num_files == 0) {
        printf("Directory is empty.\n");
        return;
    }

    printf("Files in %s:\n", dir->name);
    for (int i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

// Read a file
void read_file(Directory* dir, const char* file_name) {
    for (int i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, file_name) == 0) {
            printf("%s:\n%s", file_name, dir->files[i].content);
            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    Directory dir1, dir2;

    init_directory(&dir1);
    init_directory(&dir2);

    create_file(&dir1, "file1.txt", "Hello, world!");
    create_file(&dir1, "file2.txt", "This is a test.");

    list_files(&dir1);

    read_file(&dir1, "file1.txt");

    return 0;
}