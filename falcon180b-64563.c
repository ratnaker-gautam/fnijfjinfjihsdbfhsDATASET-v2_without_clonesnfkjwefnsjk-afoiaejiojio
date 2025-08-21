//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_directory;
} File;

File files[MAX_FILES];
int num_files;

void init() {
    num_files = 0;
    memset(files, 0, sizeof(files));
}

int add_file(char* name, int size, int is_directory) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].is_directory = is_directory;

    num_files++;

    return 0;
}

int remove_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int rename_file(char* old_name, char* new_name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int list_files() {
    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes) - %s\n", files[i].name, files[i].size, files[i].is_directory? "[DIR]" : "[FILE]");
    }
}

int main() {
    init();

    add_file("file1.txt", 10, 0);
    add_file("file2.txt", 20, 0);
    add_file("folder1", 0, 1);
    add_file("folder2", 0, 1);
    add_file("folder1/file3.txt", 30, 0);

    list_files();

    rename_file("file1.txt", "new_file1.txt");
    rename_file("folder1", "new_folder1");

    list_files();

    remove_file("folder2");

    list_files();

    return 0;
}