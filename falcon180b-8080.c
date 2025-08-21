//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char content[MAX_FILE_NAME];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char *name, int size, char *content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);

    num_files++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            break;
        }
    }
}

void list_files() {
    int i;

    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

void read_file(char *name, char *buffer, int size) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size > size) {
                printf("Error: Buffer too small.\n");
                return;
            }

            strcpy(buffer, files[i].content);

            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char *name, char *content) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);

            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 10, "Hello, world!");
    list_files();

    char buffer[MAX_FILE_NAME];
    read_file("test.txt", buffer, MAX_FILE_NAME);
    printf("%s\n", buffer);

    write_file("test.txt", "Hello again!");
    list_files();

    delete_file("test.txt");
    list_files();

    return 0;
}