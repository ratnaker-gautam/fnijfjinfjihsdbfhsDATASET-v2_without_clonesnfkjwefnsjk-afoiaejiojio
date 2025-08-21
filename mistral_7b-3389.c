//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILE_CONTENT_LENGTH 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int is_deleted;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char *name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Cannot create file. File system is full.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].is_deleted = 0;
    num_files++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0 && files[i].is_deleted == 0) {
            files[i].is_deleted = 1;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char *name, char *buffer, int *length) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0 && files[i].is_deleted == 0) {
            strcpy(buffer, files[i].content);
            *length = strlen(files[i].content);
            return;
        }
    }

    *length = 0;
    printf("Error: File not found.\n");
}

void write_file(char *name, char *content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0 && files[i].is_deleted == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }

    create_file(name);
    strcpy(files[num_files - 1].content, content);
}

int main() {
    char name[MAX_FILE_NAME_LENGTH];
    char buffer[MAX_FILE_CONTENT_LENGTH];
    int length;

    create_file("test.txt");
    write_file("test.txt", "Hello, World!");
    read_file("test.txt", buffer, &length);
    printf("Content of test.txt: %s\n", buffer);

    delete_file("test.txt");

    return 0;
}