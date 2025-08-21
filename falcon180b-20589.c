//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_FILE_NAME_SIZE 256
#define MAX_FILE_SIZE 1000000
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    int size;
    time_t timestamp;
} File;

int num_files = 0;
File files[MAX_NUM_FILES];

void create_file(char *name, int size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    File new_file;
    strcpy(new_file.name, name);
    new_file.size = size;
    new_file.timestamp = time(NULL);

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    files[num_files++] = new_file;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], (num_files - i - 1) * sizeof(File));
            break;
        }
    }
}

void rename_file(char *old_name, char *new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void list_files() {
    printf("Files:\n");
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("test.txt", 42);
    create_file("test2.txt", 1337);
    list_files();

    rename_file("test.txt", "test3.txt");
    list_files();

    delete_file("test2.txt");
    list_files();

    return 0;
}