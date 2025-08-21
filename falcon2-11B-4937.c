//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

struct file {
    char name[MAX_FILE_NAME_LENGTH];
    char data[MAX_FILE_SIZE];
};

struct file* createFile(char* name) {
    struct file* file = (struct file*)malloc(sizeof(struct file));
    if (!file) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    strncpy(file->name, name, MAX_FILE_NAME_LENGTH);
    file->data[0] = '\0';
    return file;
}

void deleteFile(struct file* file) {
    if (file) {
        free(file);
    }
}

void printFile(struct file* file) {
    printf("File Name: %s\n", file->name);
    printf("File Content: %s\n", file->data);
}

int main() {
    struct file* file1 = createFile("file1.txt");
    struct file* file2 = createFile("file2.txt");

    if (file1) {
        file1->data[0] = 'a';
        file1->data[1] = 'b';
        file1->data[2] = 'c';
        file1->data[3] = '\0';
        printf("File 1: %s\n", file1->name);
        printf("File 1 Content: %s\n", file1->data);
    }

    if (file2) {
        file2->data[0] = 'd';
        file2->data[1] = 'e';
        file2->data[2] = 'f';
        file2->data[3] = '\0';
        printf("File 2: %s\n", file2->name);
        printf("File 2 Content: %s\n", file2->data);
    }

    deleteFile(file1);
    deleteFile(file2);

    return 0;
}