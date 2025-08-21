//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char content[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char *name, int size) {
    strncpy(files[num_files].name, name, MAX_FILE_NAME_LEN);
    files[num_files].size = size;
    num_files++;
}

void write_file(int index, char *content) {
    strncpy(files[index].content, content, MAX_FILE_SIZE);
}

void read_file(int index) {
    printf("File name: %s\n", files[index].name);
    printf("File size: %d\n", files[index].size);
    printf("File content:\n%s\n", files[index].content);
}

void delete_file(int index) {
    memset(&files[index], 0, sizeof(File));
    num_files--;
}

void list_files() {
    printf("File list:\n");
    for (int i = 0; i < num_files; i++) {
        printf(" %d. %s\n", i+1, files[i].name);
    }
}

int main() {
    create_file("test.txt", 100);
    write_file(0, "This is a test file.");
    read_file(0);
    delete_file(0);
    list_files();
    return 0;
}