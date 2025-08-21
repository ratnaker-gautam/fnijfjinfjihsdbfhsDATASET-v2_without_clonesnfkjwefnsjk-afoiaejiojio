//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_NUM_FILES 100
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char *name) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, sizeof(files[i].data));
            strcpy(files[i].name, "");
            files[i].size = 0;
            break;
        }
    }
}

void write_to_file(char *name, char *data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size + size > MAX_FILE_SIZE) {
                printf("Error: File is full.\n");
                return;
            }

            strcat(files[i].data, data);
            files[i].size += size;
            break;
        }
    }
}

void read_from_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File contents:\n%s\n", files[i].data);
            break;
        }
    }
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!", 13);
    read_from_file("test.txt");
    delete_file("test.txt");

    return 0;
}