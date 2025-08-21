//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_CONTENT_LEN 1000
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_content[MAX_FILE_CONTENT_LEN];
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char* file_name) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    File new_file;
    strcpy(new_file.file_name, file_name);
    new_file.file_content[0] = '\0';

    files[num_files++] = new_file;

    printf("File created: %s\n", file_name);
}

void delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(files[i].file_content, 0, MAX_FILE_CONTENT_LEN);
            strcpy(files[i].file_name, "");
            printf("File deleted: %s\n", file_name);
            return;
        }
    }

    printf("File not found: %s\n", file_name);
}

void rename_file(char* old_file_name, char* new_file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, old_file_name) == 0) {
            strcpy(files[i].file_name, new_file_name);
            printf("File renamed: %s -> %s\n", old_file_name, new_file_name);
            return;
        }
    }

    printf("File not found: %s\n", old_file_name);
}

void read_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("File content: %s\n", files[i].file_content);
            return;
        }
    }

    printf("File not found: %s\n", file_name);
}

void write_file(char* file_name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strcpy(files[i].file_content, content);
            printf("File updated: %s\n", file_name);
            return;
        }
    }

    printf("File not found: %s\n", file_name);
}

int main() {
    create_file("test1.txt");
    create_file("test2.txt");

    write_file("test1.txt", "Hello world!");
    write_file("test2.txt", "This is a test.");

    read_file("test1.txt");
    read_file("test2.txt");

    rename_file("test1.txt", "file1.txt");

    delete_file("test2.txt");

    return 0;
}