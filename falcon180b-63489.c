//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH + 1];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int file_count = 0;
File files[MAX_FILES];

void create_file(char *name, int size, char *content) {
    if (file_count >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        exit(1);
    }

    strcpy(files[file_count].name, name);
    files[file_count].size = size;
    strcpy(files[file_count].content, content);

    file_count++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            file_count--;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void rename_file(char *old_name, char *new_name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            printf("File '%s' renamed to '%s'.\n", old_name, new_name);
            return;
        }
    }

    printf("File '%s' not found.\n", old_name);
}

void display_files() {
    int i;

    for (i = 0; i < file_count; i++) {
        printf("File %d: Name = %s, Size = %d\n", i + 1, files[i].name, files[i].size);
    }
}

void write_to_file(char *name, char *content) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            printf("Content of file '%s' updated.\n", name);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void read_from_file(char *name) {
    int i;

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of file '%s':\n%s", name, files[i].content);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

int main() {
    create_file("test1.txt", 10, "Hello World!");
    create_file("test2.txt", 20, "Alan Turing is awesome!");

    display_files();

    rename_file("test1.txt", "hello.txt");

    display_files();

    write_to_file("hello.txt", "Hello Turing!");

    display_files();

    read_from_file("hello.txt");

    delete_file("hello.txt");

    display_files();

    return 0;
}