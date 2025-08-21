//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_NAME_LENGTH];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    strncpy(files[num_files].name, name, MAX_FILE_NAME_LENGTH);
    files[num_files].size = size;
    strncpy(files[num_files].content, "", MAX_FILE_NAME_LENGTH);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            break;
        }
    }
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of %s:\n%s\n", files[i].name, files[i].content);
            break;
        }
    }
}

void write_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(files[i].content, content, MAX_FILE_NAME_LENGTH);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    create_file("example.txt", 20);
    read_file("test.txt");
    write_file("test.txt", "Hello World!");
    read_file("test.txt");
    delete_file("example.txt");
    read_file("example.txt");
    return 0;
}