//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_SIZE];
    int file_size;
} File;

void create_file(File* file, char* file_name) {
    strcpy(file->file_name, file_name);
    file->file_size = 0;
}

void append_to_file(File* file, char* content) {
    int content_length = strlen(content);
    if (file->file_size + content_length > MAX_FILE_SIZE) {
        printf("Error: File size limit exceeded.\n");
        return;
    }
    strcat(file->file_content, content);
    file->file_size += content_length;
}

void read_from_file(File* file) {
    if (file->file_size == 0) {
        printf("File is empty.\n");
        return;
    }
    printf("File content:\n%s", file->file_content);
}

int main() {
    File file1;
    create_file(&file1, "file1.txt");
    append_to_file(&file1, "Hello, world!");
    read_from_file(&file1);

    File file2;
    create_file(&file2, "file2.txt");
    append_to_file(&file2, "This is a test.");
    read_from_file(&file2);

    return 0;
}