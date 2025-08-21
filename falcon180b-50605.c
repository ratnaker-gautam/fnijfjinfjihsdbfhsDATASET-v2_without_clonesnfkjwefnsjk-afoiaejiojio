//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 100000

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char data[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    File* new_file = &files[num_files];
    strcpy(new_file->name, name);
    new_file->size = size;

    printf("File '%s' created.\n", name);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' deleted.\n", name);
            num_files--;
            break;
        }
    }
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s':\n", name);
            printf("%s", files[i].data);
            break;
        }
    }
}

void write_file(char* name, char* data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            printf("File '%s' updated.\n", name);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}