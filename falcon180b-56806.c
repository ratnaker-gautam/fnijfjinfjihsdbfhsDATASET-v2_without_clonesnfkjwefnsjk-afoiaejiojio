//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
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

void delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, files[i].size);
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
            return;
        }
    }
    printf("Error: File not found.\n");
}

void write_to_file(char *name, char *content) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }
    printf("Error: File not found.\n");
}

void read_from_file(char *name, char *buffer) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(buffer, files[i].content);
            return;
        }
    }
    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10);
    write_to_file("test.txt", "Hello, world!");
    char buffer[50];
    read_from_file("test.txt", buffer);
    printf("%s\n", buffer);
    delete_file("test.txt");
    return 0;
}