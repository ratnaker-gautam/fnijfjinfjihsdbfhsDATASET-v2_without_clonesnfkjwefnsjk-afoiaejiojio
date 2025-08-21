//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000000
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char *data;
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char *name, int size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: too many files.\n");
        return;
    }

    File *file = &files[num_files];
    strcpy(file->name, name);
    file->size = size;
    file->data = malloc(size);
    if (file->data == NULL) {
        printf("Error: out of memory.\n");
        return;
    }

    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            free(files[i].data);
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return;
        }
    }

    printf("Error: file not found.\n");
}

void read_file(char *name, char *buffer, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size <= size) {
                strncpy(buffer, files[i].data, files[i].size);
                buffer[files[i].size] = '\0';
            } else {
                strncpy(buffer, files[i].data, size);
                buffer[size - 1] = '\0';
            }

            return;
        }
    }

    printf("Error: file not found.\n");
}

void write_file(char *name, char *buffer) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, buffer);
            return;
        }
    }

    printf("Error: file not found.\n");
}

int main() {
    create_file("test.txt", 100);
    write_file("test.txt", "Hello, world!");
    char buffer[100];
    read_file("test.txt", buffer, 100);
    printf("%s\n", buffer);
    delete_file("test.txt");

    return 0;
}