//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 100
#define MAX_FILENAME_LENGTH 20
#define MAX_NUM_FILES 10

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int filesize;
} file_t;

file_t files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char *filename) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    file_t *new_file = &files[num_files];
    strcpy(new_file->filename, filename);
    new_file->filesize = 0;
    num_files++;

    printf("File created: %s\n", filename);
}

void write_to_file(char *filename, char *content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(filename, files[i].filename) == 0) {
            if (files[i].filesize >= MAX_FILE_SIZE - strlen(content)) {
                printf("Error: File is full.\n");
                return;
            }

            strcat(files[i].content, content);
            files[i].filesize += strlen(content);

            printf("Content written to file: %s\n", filename);
            return;
        }
    }

    printf("File not found: %s\n", filename);
}

void read_from_file(char *filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(filename, files[i].filename) == 0) {
            printf("Content of file: %s\n%s", filename, files[i].content);
            return;
        }
    }

    printf("File not found: %s\n", filename);
}

void delete_file(char *filename) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(filename, files[i].filename) == 0) {
            memset(files[i].filename, 0, MAX_FILENAME_LENGTH);
            memset(files[i].content, 0, MAX_FILE_SIZE);
            files[i].filesize = 0;

            printf("File deleted: %s\n", filename);
            return;
        }
    }

    printf("File not found: %s\n", filename);
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    delete_file("test.txt");

    return 0;
}