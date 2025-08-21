//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 50
#define MAX_FILE_NAME_LENGTH 40
#define MAX_FILE_CONTENT_LENGTH 200

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].size = strlen(content);

    num_files++;
    printf("File '%s' created successfully.\n", name);
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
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

    printf("Error: File not found.\n");
}

void read_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File content:\n%s\n", files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    read_file("test.txt");

    rename_file("test.txt", "hello.txt");
    read_file("hello.txt");

    delete_file("hello.txt");
    printf("File deleted successfully.\n");

    return 0;
}