//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 20
#define MAX_FILE_SIZE 1024

typedef struct {
    char file_name[MAX_FILE_NAME];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* file_name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].file_name, file_name);
    files[num_files].file_size = 0;
    num_files++;
}

void write_file(char* file_name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strcat(files[i].file_content, content);
            files[i].file_size += strlen(content);
            printf("File written successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_file(char* file_name) {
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
            memset(files[i].file_name, '\0', MAX_FILE_NAME);
            memset(files[i].file_content, '\0', MAX_FILE_SIZE);
            files[i].file_size = 0;
            printf("File deleted successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world! ");
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}