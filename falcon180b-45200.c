//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char data[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void write_to_file(char* name, char* data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data + files[i].size, data);
            files[i].size += size;
            break;
        }
    }
}

void read_from_file(char* name, char* buffer, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(buffer, files[i].data, size);
            break;
        }
    }
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].data, 0, MAX_FILE_SIZE);
            num_files--;
            break;
        }
    }
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!", 13);
    char buffer[50];
    read_from_file("test.txt", buffer, 50);
    printf("%s\n", buffer);
    delete_file("test.txt");
    return 0;
}