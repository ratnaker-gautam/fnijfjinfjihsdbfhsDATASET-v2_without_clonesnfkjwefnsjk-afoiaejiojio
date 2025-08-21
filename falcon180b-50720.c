//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int size;
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* filename, char* content) {
    if (num_files >= MAX_FILES) {
        printf("No more space for files! ");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, filename) == 0) {
            printf("File already exists! ");
            return;
        }
    }

    strcpy(files[num_files].name, filename);
    strcpy(files[num_files].content, content);
    files[num_files].size = strlen(content);
    num_files++;
}

void read_file(char* filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, filename) == 0) {
            printf("%s", files[i].content);
            return;
        }
    }

    printf("File not found! ");
}

void delete_file(char* filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, filename) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].content, 0, MAX_FILE_SIZE);
            files[i].size = 0;
            printf("File deleted! ");
            return;
        }
    }

    printf("File not found! ");
}

int main() {
    create_file("hello.txt", "Hello, world! ");
    read_file("hello.txt");

    create_file("funny.txt", "Why did the programmer quit his job? He didn't get arrays! ");
    read_file("funny.txt");

    delete_file("hello.txt");
    read_file("hello.txt");

    return 0;
}