//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void init() {
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].size = 0;
    }
    num_files = 0;
}

void create_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }
    int i = num_files++;
    strcpy(files[i].name, name);
    files[i].size = 0;
}

void delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, MAX_FILE_SIZE);
            files[i].size = 0;
            printf("File %s deleted.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

void write_file(char* name, char* data, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size + size > MAX_FILE_SIZE) {
                printf("Error: File too large.\n");
                return;
            }
            strcpy(files[i].data + files[i].size, data);
            files[i].size += size;
            printf("File %s written.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

void read_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File %s:\n%s\n", name, files[i].data);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    init();
    create_file("test.txt");
    write_file("test.txt", "Hello, world!", 13);
    read_file("test.txt");
    delete_file("test.txt");
    return 0;
}