//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 100
#define MAX_FILE_SIZE 1000000
#define MAX_NUM_FILES 100

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    char contents[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char *filename) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: too many files\n");
        return;
    }

    strcpy(files[num_files].filename, filename);
    files[num_files].size = 0;
    num_files++;
}

void delete_file(char *filename) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(filename, files[i].filename) == 0) {
            break;
        }
    }

    if (i >= num_files) {
        printf("Error: file not found\n");
        return;
    }

    num_files--;

    if (i < num_files) {
        memcpy(&files[i], &files[num_files], sizeof(File));
    }
}

void write_file(char *filename, char *contents) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(filename, files[i].filename) == 0) {
            break;
        }
    }

    if (i >= num_files) {
        printf("Error: file not found\n");
        return;
    }

    strcpy(files[i].contents, contents);
    files[i].size = strlen(contents);
}

void read_file(char *filename, char *buffer, int max_size) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(filename, files[i].filename) == 0) {
            break;
        }
    }

    if (i >= num_files) {
        printf("Error: file not found\n");
        return;
    }

    if (files[i].size > max_size) {
        printf("Error: buffer too small\n");
        return;
    }

    strcpy(buffer, files[i].contents);
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!");
    read_file("test.txt", "buffer", 100);
    printf("%s\n", "buffer");
    delete_file("test.txt");

    return 0;
}