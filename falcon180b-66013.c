//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50

typedef struct {
    char name[MAX_FILE_NAME];
    char content[1000];
    int size;
} File;

File files[MAX_FILES];
int num_files;

void create_file(char* name) {
    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void write_file(int index, char* content) {
    strcat(files[index].content, content);
    files[index].size += strlen(content);
}

void read_file(int index) {
    printf("File name: %s\n", files[index].name);
    printf("File content:\n%s\n", files[index].content);
    printf("File size: %d\n", files[index].size);
}

void delete_file(int index) {
    strcpy(files[index].name, "");
    strcpy(files[index].content, "");
    files[index].size = 0;
}

int main() {
    num_files = 0;

    create_file("file1.txt");
    write_file(0, "Hello, world!");
    read_file(0);

    create_file("file2.txt");
    write_file(1, "This is a test.");
    read_file(1);

    delete_file(0);
    read_file(0);

    return 0;
}