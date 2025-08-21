//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].content[0] = '\0';

    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(name, files[i].name) == 0) {
            memset(files[i].content, 0, MAX_FILE_SIZE);
            num_files--;
            break;
        }
    }
}

void write_file(char* name, char* content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(name, files[i].name) == 0) {
            strcpy(files[i].content, content);
            break;
        }
    }
}

void read_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(name, files[i].name) == 0) {
            printf("Contents of file %s:\n%s\n", name, files[i].content);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}