//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: real-life
/*
 * File system simulation example program in a real-life style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define MAX_FILE_NAME_LEN 32
#define MAX_FILE_SIZE 1024000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    size_t size;
    char data[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[10];
    size_t num_files;
    size_t free_space;
} FileSystem;

void init_file_system(FileSystem* fs) {
    fs->num_files = 0;
    fs->free_space = BLOCK_SIZE * 1024;
}

void add_file(FileSystem* fs, char* name, char* data) {
    if (fs->num_files >= 10) {
        printf("File system is full!\n");
        return;
    }

    File* file = &fs->files[fs->num_files++];
    strcpy(file->name, name);
    file->size = strlen(data);
    strcpy(file->data, data);
    fs->free_space -= BLOCK_SIZE;
}

void remove_file(FileSystem* fs, char* name) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->free_space += BLOCK_SIZE;
            fs->num_files--;
            break;
        }
    }
}

void read_file(FileSystem* fs, char* name, char* buffer) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strcpy(buffer, fs->files[i].data);
            return;
        }
    }
}

void write_file(FileSystem* fs, char* name, char* data) {
    for (int i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            strcpy(fs->files[i].data, data);
            return;
        }
    }
}

int main() {
    FileSystem fs;
    init_file_system(&fs);

    char name[MAX_FILE_NAME_LEN];
    char data[MAX_FILE_SIZE];

    add_file(&fs, "test.txt", "Hello, World!");
    add_file(&fs, "example.txt", "This is an example file.");

    read_file(&fs, "test.txt", data);
    printf("File contents: %s\n", data);

    remove_file(&fs, "test.txt");
    printf("File system free space: %zu\n", fs.free_space);

    write_file(&fs, "example.txt", "This is an updated example file.");
    read_file(&fs, "example.txt", data);
    printf("File contents: %s\n", data);

    return 0;
}