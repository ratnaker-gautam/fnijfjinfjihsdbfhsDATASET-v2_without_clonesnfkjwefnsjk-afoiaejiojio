//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_NAME_LENGTH];
} File;

File files[MAX_FILES];
int num_files;

void create_file(char *name, int size) {
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].data, "");
    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], sizeof(File) * (num_files - i));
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

void write_to_file(char *name, char *data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            break;
        }
    }
}

void read_from_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File name: %s\nFile size: %d bytes\nFile data:\n%s\n", files[i].name, files[i].size, files[i].data);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    create_file("test2.txt", 20);
    rename_file("test.txt", "test3.txt");
    write_to_file("test3.txt", "Hello world!");
    read_from_file("test3.txt");
    delete_file("test2.txt");
    return 0;
}