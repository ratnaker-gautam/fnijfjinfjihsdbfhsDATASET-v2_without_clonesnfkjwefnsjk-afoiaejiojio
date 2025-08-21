//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    int size;
    char content[MAX_FILE_SIZE];
} file_t;

void create_file(file_t* files, int num_files, char* name, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    printf("File created.\n");
    num_files++;
}

void delete_file(file_t* files, int num_files, char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, files[i].size);
            strcpy(files[i].name, "");
            printf("File deleted.\n");
            return;
        }
    }
    printf("File not found.\n");
}

void write_to_file(file_t* files, int num_files, char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            printf("Content written to file.\n");
            return;
        }
    }
    printf("File not found.\n");
}

void read_from_file(file_t* files, int num_files, char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of file: %s\n", files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    file_t files[100];
    int num_files = 0;

    create_file(files, num_files, "test.txt", 10);
    write_to_file(files, num_files, "test.txt", "Hello world!");
    read_from_file(files, num_files, "test.txt");
    delete_file(files, num_files, "test.txt");

    return 0;
}