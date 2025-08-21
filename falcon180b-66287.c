//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024*1024*10 // 10 MB

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File *files = NULL;

void init() {
    num_files = 0;
    files = (File*) malloc(MAX_FILES * sizeof(File));
    memset(files, 0, MAX_FILES * sizeof(File));
}

int create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return -1;
    }

    int index = num_files++;
    strcpy(files[index].name, name);
    files[index].size = size;

    return index;
}

int read_file(int file_index, char *buffer, int buffer_size) {
    if (file_index < 0 || file_index >= num_files) {
        printf("Error: Invalid file index\n");
        return -1;
    }

    int file_size = files[file_index].size;
    if (buffer_size > file_size) {
        printf("Error: Buffer size too large\n");
        return -1;
    }

    memcpy(buffer, files[file_index].data, file_size);
    return file_size;
}

int write_file(int file_index, char *buffer, int buffer_size) {
    if (file_index < 0 || file_index >= num_files) {
        printf("Error: Invalid file index\n");
        return -1;
    }

    int file_size = files[file_index].size;
    if (buffer_size > file_size) {
        printf("Error: Buffer size too large\n");
        return -1;
    }

    memcpy(files[file_index].data, buffer, buffer_size);
    return buffer_size;
}

void delete_file(int file_index) {
    if (file_index < 0 || file_index >= num_files) {
        printf("Error: Invalid file index\n");
        return;
    }

    memset(&files[file_index], 0, sizeof(File));
    num_files--;
}

int main() {
    init();

    int file_index = create_file("test.txt", 10);
    char buffer[10] = "hello";
    int bytes_written = write_file(file_index, buffer, strlen(buffer));
    printf("Bytes written: %d\n", bytes_written);

    char read_buffer[10];
    int bytes_read = read_file(file_index, read_buffer, sizeof(read_buffer));
    printf("Bytes read: %d\n", bytes_read);
    printf("Read buffer: %s\n", read_buffer);

    delete_file(file_index);

    return 0;
}