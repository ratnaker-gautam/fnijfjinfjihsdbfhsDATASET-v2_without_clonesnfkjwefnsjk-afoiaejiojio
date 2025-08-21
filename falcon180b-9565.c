//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int file_count = 0;
File files[MAX_FILES];

void create_file(char* name, int size, char* content) {
    if (file_count >= MAX_FILES) {
        printf("File system is full.\n");
        return;
    }

    strcpy(files[file_count].name, name);
    files[file_count].size = size;
    strcpy(files[file_count].content, content);

    file_count++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            file_count--;
            return;
        }
    }

    printf("File not found.\n");
}

void list_files() {
    int i;

    for (i = 0; i < file_count; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

void read_file(char* name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].content);
            return;
        }
    }

    printf("File not found.\n");
}

void write_file(char* name, char* content) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    create_file("hello.txt", 11, "Hello, world!");
    create_file("surprise.txt", 9, "Surprise!");

    list_files();

    read_file("hello.txt");

    write_file("hello.txt", "Hello again!");

    list_files();

    delete_file("hello.txt");

    list_files();

    return 0;
}