//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024 // 1 KB

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files;

void create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;

    printf("File created successfully\n");
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            printf("File deleted successfully\n");
            return;
        }
    }

    printf("Error: File not found\n");
}

void read_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File content:\n%s\n", files[i].data);
            return;
        }
    }

    printf("Error: File not found\n");
}

void write_file(char *name, char *data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            printf("File written successfully\n");
            return;
        }
    }

    printf("Error: File not found\n");
}

int main() {
    num_files = 0;

    create_file("hello.txt", 10);
    create_file("world.txt", 20);

    read_file("hello.txt");
    read_file("world.txt");

    write_file("hello.txt", "Hello, world!");
    write_file("world.txt", "Hello, world!");

    delete_file("hello.txt");
    delete_file("world.txt");

    return 0;
}