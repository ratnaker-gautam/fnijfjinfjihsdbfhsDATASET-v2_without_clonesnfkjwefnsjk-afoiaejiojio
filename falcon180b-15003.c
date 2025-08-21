//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name, int size, char *content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);

    num_files++;
}

void list_files() {
    printf("Files:\n");
    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

void read_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s:\n%s\n", name, files[i].content);
            return;
        }
    }

    printf("File not found.\n");
}

void write_file(char *name, char *content) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            printf("File updated.\n");
            return;
        }
    }

    printf("File not found.\n");
}

void delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LEN);
            memset(files[i].content, 0, MAX_FILE_SIZE);
            printf("File deleted.\n");
            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    create_file("test.txt", 10, "Hello, world!");
    create_file("test2.txt", 20, "This is a test file.");

    list_files();

    read_file("test.txt");

    write_file("test.txt", "New content for test.txt");

    list_files();

    delete_file("test2.txt");

    list_files();

    return 0;
}