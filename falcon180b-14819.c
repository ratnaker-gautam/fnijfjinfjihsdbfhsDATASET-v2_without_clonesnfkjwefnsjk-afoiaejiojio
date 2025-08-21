//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char content[MAX_FILE_NAME_LEN];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size, char* content) {
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], sizeof(File) * (num_files - i - 1));
            break;
        }
    }
}

void list_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].content);
            break;
        }
    }
}

int main() {
    create_file("hello.txt", 13, "Hello, world!");
    create_file("goodbye.txt", 10, "Goodbye, world!");
    list_files();
    read_file("hello.txt");
    delete_file("goodbye.txt");
    list_files();
    read_file("hello.txt");
    return 0;
}