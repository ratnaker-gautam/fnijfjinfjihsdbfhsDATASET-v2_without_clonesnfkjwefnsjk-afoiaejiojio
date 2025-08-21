//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char data[MAX_FILE_SIZE];
} File;

typedef struct {
    File files[100];
    int num_files;
} FileSystem;

void init_filesystem(FileSystem *fs) {
    fs->num_files = 0;
}

void add_file(FileSystem *fs, char *name, int size, char *data) {
    if (fs->num_files >= 100) {
        printf("File system is full, cannot add file\n");
        return;
    }
    strcpy(fs->files[fs->num_files].name, name);
    fs->files[fs->num_files].size = size;
    memcpy(fs->files[fs->num_files].data, data, size);
    fs->num_files++;
}

void delete_file(FileSystem *fs, char *name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->num_files--;
            memmove(&fs->files[i], &fs->files[i + 1], (fs->num_files - i) * sizeof(File));
            break;
        }
    }
}

void list_files(FileSystem *fs) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        printf("%s: %d bytes\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    init_filesystem(&fs);
    add_file(&fs, "file1.txt", 10, "Hello, World!");
    add_file(&fs, "file2.txt", 20, "This is a test file.");
    delete_file(&fs, "file1.txt");
    list_files(&fs);
    return 0;
}