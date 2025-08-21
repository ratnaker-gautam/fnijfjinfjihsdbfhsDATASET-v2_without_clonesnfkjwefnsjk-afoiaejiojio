//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 1000
#define MAX_NUM_FILES 100
#define ROOT_DIR "/"

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int size;
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char* name, char* content) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].size = strlen(content);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, strlen(files[i].content));
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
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
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            files[i].size = strlen(content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    create_file("example.txt", "This is an example file.");
    read_file("test.txt");
    write_file("test.txt", "Hello again, world!");
    read_file("test.txt");
    delete_file("test.txt");
    rename_file("example.txt", "new_example.txt");
    read_file("new_example.txt");

    return 0;
}