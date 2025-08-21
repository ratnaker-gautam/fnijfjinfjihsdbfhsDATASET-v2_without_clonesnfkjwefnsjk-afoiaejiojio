//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 20

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[1024];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, "");
    num_files++;

    printf("File created.\n");
}

void delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LEN);
            memset(files[i].content, 0, 1024);
            num_files--;

            printf("File deleted.\n");
            return;
        }
    }

    printf("File not found.\n");
}

void write_to_file(char* name, char* content) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);

            printf("File written.\n");
            return;
        }
    }

    printf("File not found.\n");
}

void read_from_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of file: %s\n", files[i].content);
            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    delete_file("test.txt");

    return 0;
}