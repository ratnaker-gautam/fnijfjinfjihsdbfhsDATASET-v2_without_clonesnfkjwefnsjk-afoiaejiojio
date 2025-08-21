//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: futuristic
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
int num_files = 0;

void create_file(char *name) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: file already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    files[num_files].is_deleted = 0;

    printf("File created: %s\n", name);
    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            files[i].is_deleted = 1;
            printf("File deleted: %s\n", name);
            return;
        }
    }

    printf("Error: file not found.\n");
}

void write_file(char *name, char *data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size + size > MAX_FILE_SIZE) {
                printf("Error: file too large.\n");
                return;
            }

            strcat(files[i].name, data);
            files[i].size += size;

            printf("File written: %s\n", name);
            return;
        }
    }

    printf("Error: file not found.\n");
}

void read_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File content: %s\n", files[i].name);
            return;
        }
    }

    printf("Error: file not found.\n");
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!", 13);
    read_file("test.txt");

    delete_file("test.txt");

    return 0;
}