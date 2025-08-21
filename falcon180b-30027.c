//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    char file_content[MAX_FILE_NAME_LENGTH];
} file_t;

file_t file_system[MAX_FILES];
int num_of_files = 0;

void create_file(char* file_name, int file_size, char* file_content) {
    if (num_of_files >= MAX_FILES) {
        printf("Error: File system is full!\n");
        return;
    }
    strcpy(file_system[num_of_files].file_name, file_name);
    file_system[num_of_files].file_size = file_size;
    strcpy(file_system[num_of_files].file_content, file_content);
    num_of_files++;
}

void delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_of_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            num_of_files--;
            break;
        }
    }
}

void read_file(char* file_name, char* buffer, int buffer_size) {
    int i;
    for (i = 0; i < num_of_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            strncpy(buffer, file_system[i].file_content, buffer_size);
            break;
        }
    }
}

void write_file(char* file_name, char* buffer, int buffer_size) {
    int i;
    for (i = 0; i < num_of_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            strncpy(file_system[i].file_content, buffer, buffer_size);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10, "Hello, World!");
    create_file("file2.txt", 20, "This is the content of file2.txt");
    read_file("test.txt", "buffer", 50);
    write_file("file2.txt", "This is the new content of file2.txt", 50);
    delete_file("test.txt");
    return 0;
}