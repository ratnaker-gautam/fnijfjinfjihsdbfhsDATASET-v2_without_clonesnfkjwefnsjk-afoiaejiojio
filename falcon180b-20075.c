//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int size;
} File;

int file_count = 0;
File files[MAX_FILES];

void create_file(char *name, char *content) {
    if (file_count >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return;
    }

    strcpy(files[file_count].name, name);
    strcpy(files[file_count].content, content);
    files[file_count].size = strlen(content);

    file_count++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, strlen(files[i].content));
            files[i].size = 0;
            break;
        }
    }
}

void rename_file(char *old_name, char *new_name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void read_file(char *name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of file %s:\n%s", files[i].name, files[i].content);
            break;
        }
    }
}

void write_file(char *name, char *content) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            files[i].size = strlen(content);
            break;
        }
    }
}

int main() {
    create_file("test.txt", "Hello world!");
    read_file("test.txt");

    rename_file("test.txt", "new_file.txt");
    read_file("new_file.txt");

    delete_file("new_file.txt");

    return 0;
}