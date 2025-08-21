//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH 256

struct file {
    char name[MAX_PATH];
    int size;
};

struct filesystem {
    struct file files[100];
    int num_files;
};

int main() {
    struct filesystem fs;
    char path[MAX_PATH];
    int index;

    printf("Welcome to the Post-Apocalyptic File System!\n");
    printf("Enter a file name (or 'quit' to exit): ");
    fgets(path, sizeof(path), stdin);
    path[strcspn(path, "\n")] = '\0';

    if (strcmp(path, "quit") == 0) {
        return 0;
    }

    if (fs.num_files >= sizeof(fs.files) / sizeof(struct file)) {
        fprintf(stderr, "File system is full!\n");
        return 1;
    }

    for (index = 0; index < fs.num_files; index++) {
        if (strcmp(fs.files[index].name, path) == 0) {
            fprintf(stderr, "File already exists!\n");
            return 1;
        }
    }

    strcpy(fs.files[fs.num_files].name, path);
    fs.files[fs.num_files].size = 0;
    fs.num_files++;

    printf("File created successfully!\n");

    return 0;
}