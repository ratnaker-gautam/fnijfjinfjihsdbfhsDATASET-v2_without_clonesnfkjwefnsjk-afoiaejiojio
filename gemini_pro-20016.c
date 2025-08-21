//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512

typedef struct {
    char name[32];
    int size;
    char data[BLOCK_SIZE];
} File;

typedef struct {
    File files[100];
    int num_files;
} Directory;

Directory directory;

void create_file(char *name, int size) {
    if (directory.num_files >= 100) {
        printf("Error: Directory full.\n");
        return;
    }

    File *file = &directory.files[directory.num_files++];
    strcpy(file->name, name);
    file->size = size;
}

void write_file(char *name, char *data, int size) {
    for (int i = 0; i < directory.num_files; i++) {
        File *file = &directory.files[i];
        if (strcmp(file->name, name) == 0) {
            if (file->size < size) {
                printf("Error: File too small.\n");
                return;
            }

            memcpy(file->data, data, size);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char *name) {
    for (int i = 0; i < directory.num_files; i++) {
        File *file = &directory.files[i];
        if (strcmp(file->name, name) == 0) {
            printf("%s:\n", file->name);
            printf("%s\n", file->data);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void delete_file(char *name) {
    for (int i = 0; i < directory.num_files; i++) {
        File *file = &directory.files[i];
        if (strcmp(file->name, name) == 0) {
            for (int j = i + 1; j < directory.num_files; j++) {
                directory.files[j - 1] = directory.files[j];
            }

            directory.num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("hello.txt", 10);
    write_file("hello.txt", "Hello, world!", 13);
    read_file("hello.txt");
    delete_file("hello.txt");

    return 0;
}