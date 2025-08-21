//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024
#define MAX_DIR_SIZE 256

typedef struct {
    char name[MAX_DIR_SIZE];
    int is_file;
    int size;
    time_t timestamp;
} File;

File files[MAX_FILES];
int num_files = 0;

void init() {
    memset(files, 0, sizeof(files));
    num_files = 0;
}

int add_file(char* name, int is_file, int size, time_t timestamp) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    strncpy(files[num_files].name, name, MAX_DIR_SIZE);
    files[num_files].is_file = is_file;
    files[num_files].size = size;
    files[num_files].timestamp = timestamp;

    num_files++;

    return 0;
}

int remove_file(char* name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int list_files(char* dir) {
    int i;

    printf("Directory: %s\n", dir);

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, dir) == 0 && files[i].is_file == 0) {
            printf("File: %s\n", files[i].name);
        } else if (strcmp(files[i].name, dir) == 0 && files[i].is_file == 1) {
            printf("File: %s (%d bytes)\n", files[i].name, files[i].size);
        }
    }

    return 0;
}

int main() {
    init();

    add_file("/", 0, 0, time(NULL));
    add_file("file1.txt", 1, 1024, time(NULL));

    list_files("/");

    remove_file("file1.txt");

    list_files("/");

    return 0;
}