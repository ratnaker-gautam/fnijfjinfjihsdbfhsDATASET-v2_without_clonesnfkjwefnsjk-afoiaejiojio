//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char content[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].content[0] = '\0';
    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, MAX_FILE_SIZE);
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void write_to_file(char* name, char* content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            break;
        }
    }
}

void read_from_file(char* name, char* buffer) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(buffer, files[i].content);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt", "buffer");
    printf("%s\n", "buffer");
    delete_file("test.txt");
    rename_file("test.txt", "test2.txt");
    return 0;
}