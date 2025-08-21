//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, MAX_FILE_SIZE);
            num_files--;
            break;
        }
    }
}

void read_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File: %s\n", files[i].name);
            printf("Size: %d bytes\n", files[i].size);
            printf("Data:\n%s\n", files[i].data);
            break;
        }
    }
}

void write_file(char *name, char *data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            break;
        }
    }
}

int main() {
    create_file("case.txt", 50);
    create_file("evidence.txt", 100);
    create_file("clues.txt", 75);
    read_file("case.txt");
    write_file("evidence.txt", "The game is afoot!");
    read_file("evidence.txt");
    delete_file("clues.txt");
    read_file("clues.txt");
    return 0;
}