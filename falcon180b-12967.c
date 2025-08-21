//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
} FileSystem;

void init_filesystem(FileSystem* fs) {
    fs->num_files = 0;
}

int add_file(FileSystem* fs, char* name, char* content, int size) {
    if (fs->num_files >= MAX_FILES) {
        printf("Error: filesystem full\n");
        return -1;
    }

    strcpy(fs->files[fs->num_files].name, name);
    strcpy(fs->files[fs->num_files].content, content);
    fs->files[fs->num_files].size = size;

    fs->num_files++;

    return 0;
}

int remove_file(FileSystem* fs, char* name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            memset(fs->files[i].content, 0, sizeof(fs->files[i].content));
            fs->files[i].size = 0;
            fs->num_files--;
            return 0;
        }
    }

    printf("Error: file not found\n");
    return -1;
}

int list_files(FileSystem* fs) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }

    return 0;
}

int main() {
    FileSystem fs;
    init_filesystem(&fs);

    add_file(&fs, "hello.txt", "Hello, world!\n", 13);
    add_file(&fs, "foo.txt", "This is a test.\n", 16);

    list_files(&fs);

    remove_file(&fs, "foo.txt");

    list_files(&fs);

    return 0;
}