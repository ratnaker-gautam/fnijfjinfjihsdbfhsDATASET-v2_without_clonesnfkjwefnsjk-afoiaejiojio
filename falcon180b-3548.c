//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

void init(FileSystem* fs) {
    fs->num_files = 0;
}

int add_file(FileSystem* fs, char* name, int size, char* content) {
    if (fs->num_files >= MAX_FILES) {
        printf("Error: File system is full\n");
        return -1;
    }

    strcpy(fs->files[fs->num_files].name, name);
    fs->files[fs->num_files].size = size;
    strcpy(fs->files[fs->num_files].content, content);

    fs->num_files++;
    return 0;
}

int remove_file(FileSystem* fs, char* name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->num_files--;
            return 0;
        }
    }

    printf("Error: File not found\n");
    return -1;
}

int rename_file(FileSystem* fs, char* old_name, char* new_name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, old_name) == 0) {
            strcpy(fs->files[i].name, new_name);
            return 0;
        }
    }

    printf("Error: File not found\n");
    return -1;
}

int list_files(FileSystem* fs) {
    printf("File list:\n");
    int i;
    for (i = 0; i < fs->num_files; i++) {
        printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
    return 0;
}

int main() {
    FileSystem fs;
    init(&fs);

    add_file(&fs, "test.txt", 10, "Hello, world!");
    add_file(&fs, "test2.txt", 20, "This is a test file.");

    list_files(&fs);

    rename_file(&fs, "test.txt", "hello.txt");

    list_files(&fs);

    remove_file(&fs, "test2.txt");

    list_files(&fs);

    return 0;
}