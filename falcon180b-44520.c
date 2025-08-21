//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_SIZE 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void open_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File opened successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void close_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File closed successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char* name, int offset, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (offset >= files[i].size) {
                printf("Error: Invalid offset.\n");
                return;
            }

            if (offset + size > files[i].size) {
                size = files[i].size - offset;
            }

            printf("File content: %s\n", files[i].content + offset);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* name, int offset, char* content, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (offset >= files[i].size) {
                printf("Error: Invalid offset.\n");
                return;
            }

            if (offset + size > files[i].size) {
                size = files[i].size - offset;
            }

            strncpy(files[i].content + offset, content, size);
            printf("File written successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10);
    open_file("test.txt");
    read_file("test.txt", 0, 10);
    write_file("test.txt", 0, "Hello, world!", 13);
    close_file("test.txt");

    return 0;
}