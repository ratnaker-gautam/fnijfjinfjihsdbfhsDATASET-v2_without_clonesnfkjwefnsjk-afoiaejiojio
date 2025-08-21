//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME];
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

    strncpy(files[num_files].name, name, MAX_FILE_NAME);
    files[num_files].size = size;
    files[num_files].content[0] = '\0';
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, MAX_FILE_SIZE);
            files[i].size = 0;
            strcpy(files[i].name, "");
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
            strncpy(files[i].content, content, MAX_FILE_SIZE);
            files[i].size = strlen(content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char* name, char* buffer) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(buffer, files[i].content, MAX_FILE_SIZE);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello, world!");
    read_file("test.txt", "buffer");
    printf("%s\n", "buffer");
    delete_file("test.txt");

    return 0;
}