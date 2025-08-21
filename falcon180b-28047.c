//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name, int size, char *content) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files.\n");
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
            return;
        }
    }
    printf("Error: file not found.\n");
}

void read_file(char *name, char *buffer, int max_size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            int size = strlen(files[i].content);
            if (size > max_size) {
                size = max_size;
            }
            strncpy(buffer, files[i].content, size);
            buffer[size] = '\0';
            return;
        }
    }
    printf("Error: file not found.\n");
}

void write_file(char *name, char *content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }
    printf("Error: file not found.\n");
}

int main() {
    create_file("test.txt", 10, "Hello, world!");
    read_file("test.txt", "buffer", 100);
    printf("%s\n", "buffer");
    delete_file("test.txt");
    write_file("test.txt", "New content");
    read_file("test.txt", "buffer", 100);
    printf("%s\n", "buffer");
    return 0;
}