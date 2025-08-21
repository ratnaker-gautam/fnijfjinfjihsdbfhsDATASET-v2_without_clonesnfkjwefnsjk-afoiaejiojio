//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1000
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_NAME_LENGTH];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);

    num_files++;
}

void list_files() {
    printf("File Name\tSize\n");

    for (int i = 0; i < num_files; i++) {
        printf("%s\t%d\n", files[i].name, files[i].size);
    }
}

void read_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(name, files[i].name) == 0) {
            printf("File Content:\n%s\n", files[i].content);
            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    create_file("test.txt", 20, "This is a test file.");
    create_file("example.txt", 30, "This is an example file.");

    list_files();

    read_file("test.txt");
    read_file("example.txt");

    return 0;
}