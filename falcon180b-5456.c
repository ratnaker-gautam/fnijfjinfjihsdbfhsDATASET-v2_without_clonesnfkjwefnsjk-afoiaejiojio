//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_CONTENT_LEN 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_content[MAX_FILE_CONTENT_LEN];
    int file_size;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    strcpy(file_system[num_files].file_name, name);
    strcpy(file_system[num_files].file_content, content);
    file_system[num_files].file_size = strlen(content);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, name) == 0) {
            memset(file_system[i].file_name, 0, strlen(file_system[i].file_name));
            memset(file_system[i].file_content, 0, strlen(file_system[i].file_content));
            file_system[i].file_size = 0;
            num_files--;
            return;
        }
    }
    printf("File not found.\n");
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, old_name) == 0) {
            strcpy(file_system[i].file_name, new_name);
            return;
        }
    }
    printf("File not found.\n");
}

void view_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, name) == 0) {
            printf("File name: %s\nFile content: %s\nFile size: %d\n", file_system[i].file_name, file_system[i].file_content, file_system[i].file_size);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    view_file("test.txt");
    rename_file("test.txt", "hello.txt");
    view_file("hello.txt");
    delete_file("hello.txt");
    return 0;
}