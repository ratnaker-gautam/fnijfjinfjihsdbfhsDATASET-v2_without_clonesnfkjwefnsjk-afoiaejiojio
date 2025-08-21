//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000
#define MAX_FILE_NAME_LENGTH 50
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

File files[MAX_NUM_FILES];
int num_files = 0;

void init() {
    for (int i = 0; i < MAX_NUM_FILES; i++) {
        files[i].size = 0;
        strcpy(files[i].name, "");
        memset(files[i].data, 0, MAX_FILE_SIZE);
    }
    num_files = 0;
}

void create_file(char* name) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }
    int i = num_files;
    strcpy(files[i].name, name);
    files[i].size = 0;
    num_files++;
}

void delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].name, "");
            files[i].size = 0;
            break;
        }
    }
}

void write_to_file(char* name, char* data) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            int len = strlen(data);
            if (len > MAX_FILE_SIZE - files[i].size) {
                printf("Error: File is full.\n");
                return;
            }
            strcat(files[i].data, data);
            files[i].size += len;
            break;
        }
    }
}

void read_from_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].data);
            break;
        }
    }
}

int main() {
    init();
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    delete_file("test.txt");
    return 0;
}