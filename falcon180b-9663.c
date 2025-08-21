//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
} File;

File files[MAX_FILES];
int num_files;

void init() {
    num_files = 0;
}

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memmove(&files[i], &files[i+1], sizeof(File) * (num_files - i - 1));
            num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    int i;

    printf("Files:\n");
    for (i = 0; i < num_files; i++) {
        printf("%d. %s (%d bytes)\n", i+1, files[i].name, files[i].size);
    }
}

int main() {
    init();

    create_file("file1.txt", 1024);
    create_file("file2.txt", 2048);
    create_file("file3.txt", 4096);

    list_files();

    delete_file("file1.txt");

    list_files();

    return 0;
}