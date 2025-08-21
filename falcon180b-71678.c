//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 100000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File* files = NULL;

void create_file(char* name, int size, char* content) {
    if (num_files >= MAX_FILE_NAME_LENGTH) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    File* new_file = malloc(sizeof(File));
    strcpy(new_file->name, name);
    new_file->size = size;
    strcpy(new_file->content, content);

    files = realloc(files, sizeof(File) * ++num_files);
    files[num_files - 1] = *new_file;

    printf("File '%s' created successfully.\n", name);
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (!strcmp(files[i].name, name)) {
            free(files[i].content);
            strcpy(files[i].name, "");
            files[i].size = 0;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    if (num_files == 0) {
        printf("No files found.\n");
        return;
    }

    printf("List of files:\n");
    printf("-----------------\n");

    int i;
    for (i = 0; i < num_files; i++) {
        printf("File name: %s\n", files[i].name);
        printf("File size: %d bytes\n", files[i].size);
        printf("File content:\n%s\n", files[i].content);
        printf("\n");
    }
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (!strcmp(files[i].name, name)) {
            printf("File content:\n%s\n", files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* name, int size, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (!strcmp(files[i].name, name)) {
            if (size > MAX_FILE_SIZE) {
                printf("Error: File size exceeds limit.\n");
                return;
            }

            strcpy(files[i].content, content);
            files[i].size = size;

            printf("File '%s' updated successfully.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10, "Hello World!");
    list_files();
    read_file("test.txt");
    write_file("test.txt", 20, "This is a test file.");
    list_files();
    delete_file("test.txt");
    list_files();

    return 0;
}