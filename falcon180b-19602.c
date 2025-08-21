//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

void create_file(File *file, char *file_name) {
    strcpy(file->file_name, file_name);
    file->file_size = 0;
    strcpy(file->file_content, "");
}

void write_to_file(File *file, char *content) {
    int content_length = strlen(content);
    if (file->file_size + content_length > MAX_FILE_SIZE) {
        printf("File is full. Cannot write more.\n");
        return;
    }
    strcat(file->file_content, content);
    file->file_size += content_length;
}

void read_from_file(File *file) {
    printf("File content: %s\n", file->file_content);
}

void delete_file(File *file) {
    printf("Deleting file: %s\n", file->file_name);
    memset(file, 0, sizeof(File));
}

int main() {
    File file1;
    create_file(&file1, "file1.txt");
    write_to_file(&file1, "Hello world!");
    read_from_file(&file1);
    delete_file(&file1);

    File file2;
    create_file(&file2, "file2.txt");
    write_to_file(&file2, "This is a test file.");
    read_from_file(&file2);
    delete_file(&file2);

    return 0;
}