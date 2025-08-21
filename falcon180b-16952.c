//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_NAME_LENGTH];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, int size, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files!\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);

    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return;
        }
    }

    printf("Error: File not found!\n");
}

void view_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Name: %s\n", files[i].name);
            printf("Size: %d\n", files[i].size);
            printf("Content: %s\n", files[i].content);
            return;
        }
    }

    printf("Error: File not found!\n");
}

int main() {
    create_file("hello.txt", 10, "Hello, world!");
    create_file("goodbye.txt", 11, "Goodbye, world!");
    view_file("hello.txt");
    view_file("goodbye.txt");
    delete_file("hello.txt");
    view_file("hello.txt"); // Should print "Error: File not found!"
    return 0;
}