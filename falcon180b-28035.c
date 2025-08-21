//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_NAME_LENGTH];
} File;

void create_file(File* file, char* name, int size, char* content) {
    strcpy(file->name, name);
    file->size = size;
    strcpy(file->content, content);
}

void delete_file(File* file) {
    strcpy(file->name, "");
    file->size = 0;
    strcpy(file->content, "");
}

void rename_file(File* file, char* new_name) {
    strcpy(file->name, new_name);
}

void read_file(File* file, char* buffer) {
    strcpy(buffer, file->content);
}

void write_file(File* file, char* content) {
    strcpy(file->content, content);
}

int main() {
    File files[MAX_FILES];
    int num_files = 0;

    create_file(&files[0], "file1.txt", 10, "Hello World!");
    create_file(&files[1], "file2.txt", 20, "This is a test file.");

    printf("Number of files: %d\n", num_files);

    for (int i = 0; i < num_files; i++) {
        printf("File %d:\n", i+1);
        printf("Name: %s\n", files[i].name);
        printf("Size: %d\n", files[i].size);
        printf("Content: %s\n\n", files[i].content);
    }

    return 0;
}