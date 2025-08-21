//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* file_name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, file_name);
    num_files++;
}

void delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, file_name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], sizeof(File) * (num_files - i - 1));
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void write_file(char* file_name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, file_name) == 0) {
            strcpy(files[i].content, content);
            break;
        }
    }
}

void read_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, file_name) == 0) {
            printf("%s\n", files[i].content);
            break;
        }
    }
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    rename_file("test.txt", "hello.txt");
    read_file("hello.txt");
    delete_file("hello.txt");
    return 0;
}