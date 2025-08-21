//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    strcpy(files[num_files].content, "");

    num_files++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;

            for (int j = i; j < num_files; j++) {
                strcpy(files[j].name, files[j+1].name);
                strcpy(files[j].content, files[j+1].content);
            }

            break;
        }
    }
}

void read_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File name: %s\n", files[i].name);
            printf("File size: %d bytes\n", files[i].size);
            printf("File content:\n%s\n", files[i].content);

            break;
        }
    }
}

void write_file(char *name, char *content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);

            break;
        }
    }
}

int main() {
    create_file("test.txt");
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}