//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000000 // 1 MB

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

void create_file(File* file, char* name, int size) {
    strcpy(file->name, name);
    file->size = size;
    file->content[0] = '\0';
}

void delete_file(File* file) {
    strcpy(file->name, "");
    file->size = 0;
    file->content[0] = '\0';
}

void rename_file(File* file, char* new_name) {
    strcpy(file->name, new_name);
}

void write_to_file(File* file, char* content) {
    int content_length = strlen(content);
    if (content_length > file->size - strlen(file->content)) {
        printf("Error: File is full.\n");
        return;
    }
    strcat(file->content, content);
}

void read_from_file(File* file) {
    printf("File content:\n%s\n", file->content);
}

int main() {
    File file1, file2;

    // Create files
    create_file(&file1, "file1.txt", 100);
    create_file(&file2, "file2.txt", 200);

    // Write to files
    write_to_file(&file1, "Hello, world! ");
    write_to_file(&file2, "This is a test. ");

    // Read from files
    read_from_file(&file1);
    read_from_file(&file2);

    // Rename files
    rename_file(&file1, "new_file1.txt");
    rename_file(&file2, "new_file2.txt");

    // Delete files
    delete_file(&file1);
    delete_file(&file2);

    return 0;
}