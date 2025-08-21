//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Cannot create more files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = 0;

    num_files++;
}

void open_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' already exists.\n", name);
            return;
        }
    }

    create_file(name);
}

void write_file(char *name, char *data, int size) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcat(files[i].data, data);
            files[i].size += size;

            printf("File '%s' written.\n", name);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void read_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' contents:\n%s", name, files[i].data);

            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, MAX_FILE_SIZE);

            printf("File '%s' deleted.\n", name);

            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!\n", 13);
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}