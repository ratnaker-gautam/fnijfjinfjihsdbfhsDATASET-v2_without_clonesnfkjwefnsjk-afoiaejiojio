//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char* file_name, char* file_content) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].file_name, file_name);
    strcpy(files[num_files].file_content, file_content);
    files[num_files].file_size = strlen(file_content);

    num_files++;
}

void delete_file(char* file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(files[i].file_content, 0, MAX_FILE_SIZE);
            strcpy(files[i].file_name, "");
            files[i].file_size = 0;

            num_files--;

            printf("File '%s' deleted successfully.\n", file_name);
            return;
        }
    }

    printf("File not found.\n");
}

void read_file(char* file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("File content: %s\n", files[i].file_content);
            return;
        }
    }

    printf("File not found.\n");
}

void write_file(char* file_name, char* file_content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strcpy(files[i].file_content, file_content);
            files[i].file_size = strlen(file_content);

            printf("File '%s' updated successfully.\n", file_name);
            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    read_file("test.txt");
    write_file("test.txt", "Hello again!");
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}