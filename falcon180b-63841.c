//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_NAME_LENGTH];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(const char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].data, "");

    num_files++;
}

void delete_file(const char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;

            if (i < num_files) {
                memcpy(&files[i], &files[i+1], sizeof(File));
            }

            break;
        }
    }
}

void rename_file(const char* old_name, const char* new_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);

            break;
        }
    }
}

void write_file(const char* name, const char* data) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);

            break;
        }
    }
}

void read_file(const char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File content: %s\n", files[i].data);

            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");

    rename_file("test.txt", "hello.txt");
    read_file("hello.txt");

    delete_file("hello.txt");

    return 0;
}