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
    char content[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, MAX_FILE_SIZE);
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File name: %s\n", files[i].name);
            printf("File size: %d bytes\n", files[i].size);
            printf("File content:\n%s", files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("File %d:\n", i);
        printf("Name: %s\n", files[i].name);
        printf("Size: %d bytes\n", files[i].size);
        printf("\n");
    }
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello world!");
    read_file("test.txt");
    delete_file("test.txt");
    list_files();

    return 0;
}