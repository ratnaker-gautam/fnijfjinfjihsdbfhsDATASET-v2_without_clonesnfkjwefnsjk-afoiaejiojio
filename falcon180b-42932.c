//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024
#define MAX_FILES 50
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_data[MAX_FILE_SIZE];
    int file_size;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void init() {
    memset(file_system, 0, sizeof(file_system));
    num_files = 0;
}

int create_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            return -1;
        }
    }
    strcpy(file_system[num_files].file_name, file_name);
    num_files++;
    return 0;
}

int write_file(char* file_name, char* data, int data_size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            memcpy(file_system[i].file_data, data, data_size);
            file_system[i].file_size = data_size;
            return 0;
        }
    }
    return -1;
}

int read_file(char* file_name, char* data, int data_size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            memcpy(data, file_system[i].file_data, data_size);
            return 0;
        }
    }
    return -1;
}

int delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            memset(&file_system[i], 0, sizeof(file_system[i]));
            num_files--;
            return 0;
        }
    }
    return -1;
}

int main() {
    init();
    create_file("test.txt");
    write_file("test.txt", "Hello, world!", 13);
    char buffer[MAX_FILE_SIZE];
    read_file("test.txt", buffer, MAX_FILE_SIZE);
    printf("%s\n", buffer);
    delete_file("test.txt");
    return 0;
}