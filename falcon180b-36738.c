//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File files[MAX_FILES];
int num_files;

void init() {
    num_files = 0;
    memset(files, 0, sizeof(files));
}

int add_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    strncpy(files[num_files].name, name, MAX_FILE_NAME_LENGTH - 1);
    files[num_files].size = size;
    files[num_files].is_deleted = 0;

    num_files++;

    return 0;
}

int delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0 &&!files[i].is_deleted) {
            files[i].is_deleted = 1;
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int rename_file(char* old_name, char* new_name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0 &&!files[i].is_deleted) {
            strncpy(files[i].name, new_name, MAX_FILE_NAME_LENGTH - 1);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int list_files() {
    int i;

    for (i = 0; i < num_files; i++) {
        if (!files[i].is_deleted) {
            printf("%s (%d bytes)\n", files[i].name, files[i].size);
        }
    }

    return 0;
}

int main() {
    init();

    add_file("test1.txt", 10);
    add_file("test2.txt", 20);
    add_file("test3.txt", 30);

    list_files();

    delete_file("test2.txt");

    list_files();

    rename_file("test1.txt", "test4.txt");

    list_files();

    return 0;
}