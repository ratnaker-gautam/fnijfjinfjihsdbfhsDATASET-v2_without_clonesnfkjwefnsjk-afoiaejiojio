//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strncpy(files[num_files].name, name, MAX_FILE_NAME_LENGTH);
    strncpy(files[num_files].content, content, MAX_FILE_CONTENT_LENGTH);

    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(file_t));
            num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    int i;

    for (i = 0; i < num_files; i++) {
        printf("%s\n", files[i].name);
    }
}

void view_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    create_file("example.txt", "This is an example file.");

    list_files();

    view_file("test.txt");

    delete_file("test.txt");

    list_files();

    return 0;
}