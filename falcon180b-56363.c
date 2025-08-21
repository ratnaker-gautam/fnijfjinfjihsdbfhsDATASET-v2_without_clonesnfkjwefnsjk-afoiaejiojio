//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* file_name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].file_name, file_name);
    files[num_files].file_size = 0;
    num_files++;
}

void write_to_file(char* file_name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strcat(files[i].file_content, content);
            files[i].file_size += strlen(content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_from_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("%s", files[i].file_content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(files[i].file_name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].file_content, 0, MAX_FILE_SIZE);
            files[i].file_size = 0;
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    delete_file("test.txt");

    return 0;
}