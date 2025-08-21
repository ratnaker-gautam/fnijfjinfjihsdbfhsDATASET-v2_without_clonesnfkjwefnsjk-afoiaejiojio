//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 100

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char data[MAX_FILE_NAME_LEN];
} file_t;

int num_files = 0;
file_t files[MAX_FILES];

int add_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    int i = num_files;
    strcpy(files[i].name, name);
    files[i].size = strlen(name);

    printf("File added: %s\n", name);
    num_files++;

    return i;
}

int remove_file(int index) {
    if (index < 0 || index >= num_files) {
        printf("Error: Invalid file index.\n");
        return -1;
    }

    printf("File removed: %s\n", files[index].name);
    num_files--;

    return 0;
}

int rename_file(int index, char* new_name) {
    if (index < 0 || index >= num_files) {
        printf("Error: Invalid file index.\n");
        return -1;
    }

    strcpy(files[index].name, new_name);
    printf("File renamed: %s\n", new_name);

    return 0;
}

int read_file(int index) {
    if (index < 0 || index >= num_files) {
        printf("Error: Invalid file index.\n");
        return -1;
    }

    printf("File content: %s\n", files[index].data);

    return 0;
}

int write_file(int index, char* content) {
    if (index < 0 || index >= num_files) {
        printf("Error: Invalid file index.\n");
        return -1;
    }

    if (strlen(content) > files[index].size) {
        printf("Error: Content too long.\n");
        return -1;
    }

    strcpy(files[index].data, content);
    printf("File written: %s\n", content);

    return 0;
}

int main() {
    add_file("test.txt");
    read_file(0);
    write_file(0, "Hello, world!");
    read_file(0);
    rename_file(0, "new_test.txt");
    read_file(0);

    return 0;
}