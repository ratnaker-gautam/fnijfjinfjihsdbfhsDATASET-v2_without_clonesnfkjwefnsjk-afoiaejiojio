//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILES 10

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_open;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return;
    }

    strncpy(files[num_files].name, name, MAX_FILE_NAME_LENGTH);
    files[num_files].size = size;
    files[num_files].is_open = 0;

    num_files++;
}

int open_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0 &&!files[i].is_open) {
            files[i].is_open = 1;
            return i;
        }
    }

    printf("Error: File not found\n");
    return -1;
}

void close_file(int file_id) {
    files[file_id].is_open = 0;
}

int read_file(int file_id, char *buffer, int size) {
    int remaining_size = files[file_id].size;
    int bytes_to_read = (size < remaining_size)? size : remaining_size;

    memcpy(buffer, files[file_id].name, bytes_to_read);

    return bytes_to_read;
}

int write_file(int file_id, char *buffer, int size) {
    if (files[file_id].is_open) {
        printf("Error: File is already open\n");
        return -1;
    }

    if (size > files[file_id].size) {
        printf("Error: File is too large\n");
        return -1;
    }

    memcpy(files[file_id].name, buffer, size);
    files[file_id].size = size;

    return size;
}

int main() {
    create_file("test.txt", 10);
    int file_id = open_file("test.txt");
    char buffer[10] = "Hello";
    write_file(file_id, buffer, strlen(buffer));
    close_file(file_id);

    file_id = open_file("test.txt");
    char read_buffer[10];
    int bytes_read = read_file(file_id, read_buffer, sizeof(read_buffer));
    printf("%s\n", read_buffer);
    close_file(file_id);

    return 0;
}