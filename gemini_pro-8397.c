//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024

typedef struct {
    char name[32];
    int size;
    int blocks[NUM_BLOCKS];
} file_t;

typedef struct {
    file_t files[100];
    int num_files;
} directory_t;

directory_t directory;

void init_directory() {
    directory.num_files = 0;
}

void create_file(char *name, int size) {
    if (directory.num_files >= 100) {
        printf("Error: Directory is full.\n");
        return;
    }

    for (int i = 0; i < directory.num_files; i++) {
        if (strcmp(directory.files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    file_t file;
    strcpy(file.name, name);
    file.size = size;
    for (int i = 0; i < NUM_BLOCKS; i++) {
        file.blocks[i] = -1;
    }

    directory.files[directory.num_files++] = file;
}

void delete_file(char *name) {
    for (int i = 0; i < directory.num_files; i++) {
        if (strcmp(directory.files[i].name, name) == 0) {
            for (int j = 0; j < NUM_BLOCKS; j++) {
                if (directory.files[i].blocks[j] != -1) {
                    // TODO: Free the block.
                }
            }

            directory.num_files--;
            for (int j = i; j < directory.num_files; j++) {
                directory.files[j] = directory.files[j + 1];
            }

            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    for (int i = 0; i < directory.num_files; i++) {
        printf("%s (%d bytes)\n", directory.files[i].name, directory.files[i].size);
    }
}

int main() {
    init_directory();

    create_file("file1.txt", 1024);
    create_file("file2.txt", 2048);
    create_file("file3.txt", 4096);

    list_files();

    delete_file("file2.txt");

    list_files();

    return 0;
}