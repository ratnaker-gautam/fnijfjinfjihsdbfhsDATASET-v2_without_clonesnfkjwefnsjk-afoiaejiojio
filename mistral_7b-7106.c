//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_NAME_LENGTH 20
#define MAX_CONTENT_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_directory;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void create_file(char *name, char *content) {
    if (num_files >= MAX_FILES) {
        printf("File system is full.\n");
        return;
    }

    strcpy(file_system[num_files].name, name);
    strcpy(file_system[num_files].content, content);
    file_system[num_files].is_directory = 0;
    num_files++;
}

void create_directory(char *name) {
    if (num_files >= MAX_FILES) {
        printf("File system is full.\n");
        return;
    }

    strcpy(file_system[num_files].name, name);
    file_system[num_files].is_directory = 1;
    num_files++;
}

void print_file_system() {
    for (int i = 0; i < num_files; i++) {
        printf("%s\n", file_system[i].name);
        if (file_system[i].is_directory) {
            printf("Directory\n");
        } else {
            printf("Content: %s\n", file_system[i].content);
        }
    }
}

int main() {
    create_file("file1.txt", "Hello World!");
    create_file("file2.txt", "This is a file.");
    create_directory("folder1");
    create_directory("folder2");

    print_file_system();

    return 0;
}