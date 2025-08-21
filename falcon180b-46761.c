//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name, int size) {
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

void read_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File contents: %s\n", files[i].data);
            return;
        }
    }
    printf("Error: File not found.\n");
}

void write_file(char *name, char *data) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            return;
        }
    }
    printf("Error: File not found.\n");
}

void delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, sizeof(files[i].data));
            strcpy(files[i].name, "");
            files[i].size = 0;
            return;
        }
    }
    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    delete_file("test.txt");
    return 0;
}