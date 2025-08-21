//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_CONTENT_LENGTH 1000
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_CONTENT_LENGTH];
    int file_size;
} File;

File files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].file_name, name);
    strcpy(files[num_files].file_content, content);
    files[num_files].file_size = strlen(content);

    num_files++;
}

void read_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, name) == 0) {
            printf("File content: %s\n", files[i].file_content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, name) == 0) {
            memset(files[i].file_name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].file_content, 0, MAX_FILE_CONTENT_LENGTH);
            files[i].file_size = 0;

            num_files--;

            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    create_file("example.txt", "This is an example file.");

    read_file("test.txt");
    read_file("example.txt");

    delete_file("test.txt");

    return 0;
}