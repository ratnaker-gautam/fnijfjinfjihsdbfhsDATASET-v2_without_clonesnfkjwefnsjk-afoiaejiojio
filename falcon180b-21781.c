//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 10000
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} file_t;

file_t files[MAX_NUM_FILES];

int num_files = 0;

void create_file(char *file_name, char *file_content) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: maximum number of files reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("Error: file already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].file_name, file_name);
    strcpy(files[num_files].file_content, file_content);
    files[num_files].file_size = strlen(file_content);

    num_files++;
}

void delete_file(char *file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(files[i].file_name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].file_content, 0, MAX_FILE_SIZE);
            files[i].file_size = 0;

            num_files--;
            return;
        }
    }

    printf("Error: file not found.\n");
}

void list_files() {
    printf("File Name\t\tFile Size\n");

    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s\t\t%d\n", files[i].file_name, files[i].file_size);
    }
}

void read_file(char *file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("%s", files[i].file_content);
            return;
        }
    }

    printf("Error: file not found.\n");
}

void write_file(char *file_name, char *file_content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strcpy(files[i].file_content, file_content);
            files[i].file_size = strlen(file_content);

            printf("File updated.\n");
            return;
        }
    }

    printf("Error: file not found.\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    list_files();
    read_file("test.txt");
    write_file("test.txt", "Hello again!");
    list_files();
    delete_file("test.txt");
    list_files();

    return 0;
}