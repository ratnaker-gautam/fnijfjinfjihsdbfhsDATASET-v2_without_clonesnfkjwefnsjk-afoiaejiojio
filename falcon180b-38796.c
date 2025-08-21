//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024
#define MAX_FILES 100

typedef struct {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void write_file(char* name, char* data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size + size > MAX_FILE_SIZE) {
                printf("Error: file too large\n");
                return;
            }
            strcat(files[i].data, data);
            files[i].size += size;
            return;
        }
    }
    printf("Error: file not found\n");
}

void read_file(char* name, char* data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size < size) {
                printf("Error: file too small\n");
                return;
            }
            strncpy(data, files[i].data, size);
            return;
        }
    }
    printf("Error: file not found\n");
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, sizeof(files[i].data));
            strcpy(files[i].name, "");
            files[i].size = 0;
            return;
        }
    }
    printf("Error: file not found\n");
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!", 13);
    char buffer[32];
    read_file("test.txt", buffer, 32);
    printf("%s\n", buffer);
    delete_file("test.txt");
    return 0;
}