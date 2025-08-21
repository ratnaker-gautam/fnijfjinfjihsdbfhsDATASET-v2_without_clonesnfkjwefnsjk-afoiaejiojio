//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a file in the file system
typedef struct {
    char name[100];
    char content[10000];
    int size;
} File;

// Structure to represent a directory in the file system
typedef struct {
    char name[100];
    File* files;
    int num_files;
} Directory;

void create_file(File* file, char* name, char* content, int size) {
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = size;
}

void create_directory(Directory* dir, char* name) {
    strcpy(dir->name, name);
    dir->num_files = 0;
    dir->files = NULL;
}

int main() {
    // Create a root directory
    Directory root_dir;
    create_directory(&root_dir, "/");

    // Create a file in the root directory
    File file1;
    create_file(&file1, "file1.txt", "This is the content of file1.txt", 10);

    // Create a subdirectory in the root directory
    Directory subdir;
    create_directory(&subdir, "/subdir");

    // Create a file in the subdirectory
    File file2;
    create_file(&file2, "file2.txt", "This is the content of file2.txt", 20);

    // Print the contents of the root directory
    printf("Contents of root directory:\n");
    printf("Name: %s\n", root_dir.name);
    printf("Number of files: %d\n", root_dir.num_files);
    printf("Files:\n");
    for (int i = 0; i < root_dir.num_files; i++) {
        printf("Name: %s\n", root_dir.files[i].name);
        printf("Content: %s\n", root_dir.files[i].content);
    }

    // Print the contents of the subdirectory
    printf("\nContents of subdirectory:\n");
    printf("Name: %s\n", subdir.name);
    printf("Number of files: %d\n", subdir.num_files);
    printf("Files:\n");
    for (int i = 0; i < subdir.num_files; i++) {
        printf("Name: %s\n", subdir.files[i].name);
        printf("Content: %s\n", subdir.files[i].content);
    }

    return 0;
}