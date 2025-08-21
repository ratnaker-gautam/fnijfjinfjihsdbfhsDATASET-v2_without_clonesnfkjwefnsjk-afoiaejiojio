//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: file already exists\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File contents:\n%s\n", files[i].data);
            return;
        }
    }

    printf("Error: file not found\n");
}

void write_file(char* name, char* data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            return;
        }
    }

    printf("Error: file not found\n");
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return;
        }
    }

    printf("Error: file not found\n");
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello World!");
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}