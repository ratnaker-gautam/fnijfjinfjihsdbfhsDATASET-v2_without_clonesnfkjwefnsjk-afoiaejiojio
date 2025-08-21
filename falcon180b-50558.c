//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 10000
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
} File;

File files[MAX_NUM_FILES];
int num_files;

void create_file(char *name, int size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Too many files.\n");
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

void delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memmove(&files[i], &files[i+1], sizeof(File) * (num_files - i - 1));
            num_files--;
            return;
        }
    }
    printf("Error: File not found.\n");
}

void list_files() {
    printf("Files:\n");
    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("hello.txt", 13);
    create_file("world.txt", 6);
    list_files();
    delete_file("hello.txt");
    list_files();
    return 0;
}