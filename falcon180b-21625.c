//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

void create_file(File *file, char *name, int size) {
    strcpy(file->name, name);
    file->size = size;
    memset(file->content, 0, size);
}

void delete_file(File *file) {
    memset(file, 0, sizeof(File));
}

void read_file(File *file, char *buffer, int buffer_size) {
    int bytes_to_read = file->size < buffer_size? file->size : buffer_size;
    memcpy(buffer, file->content, bytes_to_read);
}

void write_file(File *file, char *buffer, int buffer_size) {
    int bytes_to_write = file->size < buffer_size? file->size : buffer_size;
    memcpy(file->content, buffer, bytes_to_write);
}

int main() {
    File file1;
    create_file(&file1, "file1.txt", 100);
    write_file(&file1, "Hello, world!", 13);
    printf("File 1 content: %s\n", file1.content);

    File file2;
    create_file(&file2, "file2.txt", 50);
    write_file(&file2, "This is file 2", 16);
    printf("File 2 content: %s\n", file2.content);

    char buffer[50];
    read_file(&file1, buffer, 50);
    printf("Buffer content: %s\n", buffer);

    delete_file(&file1);
    delete_file(&file2);

    return 0;
}