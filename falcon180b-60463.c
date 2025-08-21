//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File files[MAX_FILES];
int num_files = 0;

void init() {
    memset(files, 0, sizeof(files));
    num_files = 0;
}

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(name, files[i].name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].is_deleted = 0;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(name, files[i].name) == 0) {
            files[i].is_deleted = 1;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    printf("Files:\n");
    int i;
    for (i = 0; i < num_files; i++) {
        if (files[i].is_deleted == 0) {
            printf("%s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

int main() {
    init();

    create_file("data.txt", 1024);
    create_file("program.exe", 4096);

    list_files();

    delete_file("data.txt");

    list_files();

    return 0;
}