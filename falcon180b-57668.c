//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 100
#define MAX_FILE_SYSTEM_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char content[MAX_FILE_SYSTEM_SIZE];
    int size;
} File;

typedef struct {
    File files[MAX_FILE_SYSTEM_SIZE];
    int num_files;
} FileSystem;

void init_filesystem(FileSystem *fs) {
    fs->num_files = 0;
}

int add_file(FileSystem *fs, char *name, char *content, int size) {
    if (fs->num_files >= MAX_FILE_SYSTEM_SIZE) {
        printf("Error: File system is full.\n");
        return -1;
    }

    File *file = &(fs->files[fs->num_files]);
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = size;

    fs->num_files++;

    return 0;
}

int remove_file(FileSystem *fs, char *name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->num_files--;
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int rename_file(FileSystem *fs, char *old_name, char *new_name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, old_name) == 0) {
            strcpy(fs->files[i].name, new_name);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int list_files(FileSystem *fs) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    init_filesystem(&fs);

    add_file(&fs, "hello.txt", "Hello, world!", 13);
    add_file(&fs, "test.txt", "This is a test file.", 17);

    list_files(&fs);

    rename_file(&fs, "hello.txt", "hi.txt");

    list_files(&fs);

    remove_file(&fs, "test.txt");

    list_files(&fs);

    return 0;
}