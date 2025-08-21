//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 1000

typedef struct file_t {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int size;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int file_index = num_files++;
    strcpy(files[file_index].name, name);
    strcpy(files[file_index].content, content);
    files[file_index].size = strlen(content);

    printf("File '%s' created successfully.\n", name);
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].content, 0, MAX_FILE_CONTENT_LENGTH);
            files[i].size = 0;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            printf("File '%s' renamed to '%s' successfully.\n", old_name, new_name);
            return;
        }
    }

    printf("File '%s' not found.\n", old_name);
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File content: %s\n", files[i].content);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

int main() {
    create_file("test.txt", "Hello, world!");
    read_file("test.txt");
    rename_file("test.txt", "hello.txt");
    read_file("hello.txt");
    delete_file("hello.txt");

    return 0;
}