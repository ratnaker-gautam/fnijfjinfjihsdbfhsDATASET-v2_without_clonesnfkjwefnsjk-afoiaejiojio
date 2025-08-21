//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_data[MAX_FILE_SIZE];
    int file_size;
} File;

File files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char* file_name, char* file_data, int file_size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].file_name, file_name);
    strcpy(files[num_files].file_data, file_data);
    files[num_files].file_size = file_size;

    num_files++;
}

void read_file(char* file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            printf("File Data: %s\n", files[i].file_data);
            printf("File Size: %d\n", files[i].file_size);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* file_name, char* file_data, int file_size) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            strcpy(files[i].file_data, file_data);
            files[i].file_size = file_size;

            printf("File updated successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void delete_file(char* file_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].file_name, file_name) == 0) {
            memset(&files[i], 0, sizeof(File));
            printf("File deleted successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", "This is a test file.", 32);
    read_file("test.txt");
    write_file("test.txt", "This is an updated test file.", 45);
    read_file("test.txt");
    delete_file("test.txt");
    read_file("test.txt");

    return 0;
}