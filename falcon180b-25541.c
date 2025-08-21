//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char *name) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Too many files\n");
        return;
    }

    file_t *file = &files[num_files];
    strcpy(file->name, name);
    file->size = 0;

    num_files++;
}

void write_to_file(char *name, char *data, int length) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size + length > MAX_FILE_SIZE) {
                printf("Error: File is full\n");
                return;
            }

            strncat(files[i].data, data, length);
            files[i].size += length;

            return;
        }
    }

    printf("Error: File not found\n");
}

void read_from_file(char *name, char *buffer, int length) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size < length) {
                strncpy(buffer, files[i].data, files[i].size);
            } else {
                strncpy(buffer, files[i].data, length);
            }

            return;
        }
    }

    printf("Error: File not found\n");
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(file_t));
            num_files--;

            return;
        }
    }

    printf("Error: File not found\n");
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!", strlen("Hello, world!"));
    char buffer[MAX_FILE_SIZE];
    read_from_file("test.txt", buffer, MAX_FILE_SIZE);
    printf("%s\n", buffer);
    delete_file("test.txt");

    return 0;
}