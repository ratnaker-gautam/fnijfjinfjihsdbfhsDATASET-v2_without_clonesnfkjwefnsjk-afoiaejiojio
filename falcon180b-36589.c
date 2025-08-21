//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LEN 100
#define MAX_FILES 100
#define MAX_FILE_SIZE 100000

typedef struct {
    char filename[MAX_FILENAME_LEN];
    int size;
    char content[MAX_FILE_SIZE];
} File;

void create_file(File* files, int num_files, char* filename, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            printf("File already exists.\n");
            return;
        }
    }
    strcpy(files[num_files].filename, filename);
    files[num_files].size = size;
    strcpy(files[num_files].content, "");
}

void read_file(File* files, int num_files, char* filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            printf("%s", files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

void write_file(File* files, int num_files, char* filename, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }
    printf("File not found.\n");
}

void delete_file(File* files, int num_files, char* filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            memset(files[i].filename, 0, MAX_FILENAME_LEN);
            memset(files[i].content, 0, MAX_FILE_SIZE);
            printf("File deleted.\n");
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    File files[MAX_FILES];
    int num_files = 0;

    create_file(files, num_files, "test.txt", 50);
    write_file(files, num_files, "test.txt", "Hello, world!");
    read_file(files, num_files, "test.txt");
    delete_file(files, num_files, "test.txt");

    return 0;
}