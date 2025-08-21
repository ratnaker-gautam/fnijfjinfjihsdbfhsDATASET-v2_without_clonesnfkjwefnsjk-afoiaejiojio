//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[100];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }
    strcpy(files[num_files].name, name);
    printf("File %s created.\n", name);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File %s deleted.\n", name);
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
            printf("File %s renamed to %s.\n", old_name, new_name);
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
            printf("File %s written.\n", name);
            return;
        }
    }
    printf("Error: File not found.\n");
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of file %s:\n%s", name, files[i].content);
            return;
        }
    }
    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    rename_file("test.txt", "new_test.txt");
    read_file("new_test.txt");
    delete_file("new_test.txt");
    return 0;
}