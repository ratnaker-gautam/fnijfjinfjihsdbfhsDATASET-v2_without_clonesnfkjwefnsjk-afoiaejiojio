//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define NUM_FILES 10
#define FILE_SIZE 50
#define FILE_NAME_LEN 10

typedef struct {
    char name[FILE_NAME_LEN + 1];
    bool is_free;
    char content[FILE_SIZE];
} FileSystemEntry;

FileSystemEntry file_system[NUM_FILES];

void init_file_system() {
    for (int i = 0; i < NUM_FILES; ++i) {
        strcpy(file_system[i].name, "");
        file_system[i].is_free = true;
    }
}

int create_file(const char *name) {
    for (int i = 0; i < NUM_FILES; ++i) {
        if (file_system[i].is_free) {
            strcpy(file_system[i].name, name);
            file_system[i].is_free = false;
            return i;
        }
    }
    return -1;
}

int open_file(const char *name, char *content, int *size) {
    for (int i = 0; i < NUM_FILES; ++i) {
        if (strcmp(file_system[i].name, name) == 0 && file_system[i].is_free == false) {
            *size = FILE_SIZE;
            strcpy(content, file_system[i].content);
            return i;
        }
    }
    return -1;
}

void close_file(int file_index) {
    if (file_index >= 0 && file_index < NUM_FILES && file_system[file_index].is_free == false) {
        file_system[file_index].is_free = true;
        strcpy(file_system[file_index].name, "");
    }
}

int main() {
    init_file_system();

    int file_index = create_file("example.txt");
    if (file_index >= 0) {
        printf("File created successfully with index %d\n", file_index);

        strcpy(file_system[file_index].content, "Hello, World!");

        char content[FILE_SIZE];
        int size;
        int opened_file_index = open_file("example.txt", content, &size);
        if (opened_file_index >= 0) {
            printf("File content:\n%s\n", content);
            close_file(opened_file_index);
        } else {
            printf("Failed to open file.\n");
        }

        close_file(file_index);
    } else {
        printf("Failed to create file.\n");
    }

    return 0;
}