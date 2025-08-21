//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_CONTENT_LEN 1000
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_content[MAX_FILE_CONTENT_LEN];
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char *file_name, char *file_content) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int i = 0;
    while (i < MAX_FILE_NAME_LEN && file_name[i]!= '\0') {
        if (!isalpha(file_name[i])) {
            printf("Error: Invalid file name.\n");
            return;
        }
        files[num_files].file_name[i] = tolower(file_name[i]);
        i++;
    }
    files[num_files].file_name[i] = '\0';

    i = 0;
    while (i < MAX_FILE_CONTENT_LEN && file_content[i]!= '\0') {
        files[num_files].file_content[i] = file_content[i];
        i++;
    }
    files[num_files].file_content[i] = '\0';

    num_files++;
    printf("File created successfully.\n");
}

void read_file(char *file_name) {
    int i = 0;
    while (i < num_files) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("File content: %s\n", files[i].file_content);
            return;
        }
        i++;
    }
    printf("File not found.\n");
}

void delete_file(char *file_name) {
    int i = 0;
    while (i < num_files) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(files[i].file_name, '\0', MAX_FILE_NAME_LEN);
            memset(files[i].file_content, '\0', MAX_FILE_CONTENT_LEN);
            printf("File deleted successfully.\n");
            return;
        }
        i++;
    }
    printf("File not found.\n");
}

int main() {
    create_file("hello.txt", "Hello, world!");
    read_file("hello.txt");
    delete_file("hello.txt");

    return 0;
}