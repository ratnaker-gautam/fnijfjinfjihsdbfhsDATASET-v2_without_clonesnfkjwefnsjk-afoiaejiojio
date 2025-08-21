//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_SIZE 1000
#define MAX_DIRECTORY_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
} File;

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    File *files[MAX_DIRECTORY_SIZE];
    int num_files;
} Directory;

void create_file(File *file, char *name, int size) {
    strcpy(file->name, name);
    file->size = size;
}

void create_directory(Directory *dir, char *name) {
    strcpy(dir->name, name);
    dir->num_files = 0;
}

void add_file_to_directory(Directory *dir, File *file) {
    dir->files[dir->num_files++] = file;
}

int main() {
    Directory root;
    create_directory(&root, "root");

    File file1;
    create_file(&file1, "file1.txt", 100);
    add_file_to_directory(&root, &file1);

    File file2;
    create_file(&file2, "file2.txt", 200);
    add_file_to_directory(&root, &file2);

    File file3;
    create_file(&file3, "file3.txt", 300);
    add_file_to_directory(&root, &file3);

    Directory dir1;
    create_directory(&dir1, "dir1");

    File file4;
    create_file(&file4, "file4.txt", 400);
    add_file_to_directory(&dir1, &file4);

    add_file_to_directory(&root, &dir1);

    return 0;
}