//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File files[MAX_FILES];
int num_files;

void initialize() {
    memset(files, 0, sizeof(files));
    num_files = 0;
}

int create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        return -1;
    }

    strncpy(files[num_files].name, name, MAX_FILE_NAME_LENGTH);
    files[num_files].size = size;
    files[num_files].is_deleted = 0;

    num_files++;
    return num_files - 1;
}

int delete_file(int index) {
    if (index < 0 || index >= num_files) {
        return -1;
    }

    files[index].is_deleted = 1;
    return 0;
}

int rename_file(int index, char* new_name) {
    if (index < 0 || index >= num_files) {
        return -1;
    }

    strncpy(files[index].name, new_name, MAX_FILE_NAME_LENGTH);
    return 0;
}

int read_file(int index, char* buffer, int max_size) {
    if (index < 0 || index >= num_files) {
        return -1;
    }

    if (files[index].is_deleted) {
        return -1;
    }

    if (files[index].size > max_size) {
        return -1;
    }

    strncpy(buffer, files[index].name, files[index].size);
    return files[index].size;
}

int write_file(int index, char* buffer, int size) {
    if (index < 0 || index >= num_files) {
        return -1;
    }

    if (files[index].is_deleted) {
        return -1;
    }

    if (size > MAX_FILE_SIZE) {
        return -1;
    }

    strncpy(files[index].name, buffer, size);
    files[index].size = size;
    return 0;
}

int main() {
    initialize();

    int index = create_file("test.txt", 10);
    printf("Create file: %d\n", index);

    index = create_file("test2.txt", 20);
    printf("Create file: %d\n", index);

    rename_file(0, "new_test.txt");
    printf("Rename file: %d\n", 0);

    write_file(0, "Hello world!", 11);
    printf("Write file: %d\n", 0);

    char buffer[50];
    read_file(0, buffer, 50);
    printf("Read file: %s\n", buffer);

    delete_file(1);
    printf("Delete file: %d\n", 1);

    return 0;
}