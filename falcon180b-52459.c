//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_SIZE];
    int size;
} file_t;

file_t files[10];
int num_files = 0;

void create_file(char* name) {
    if (num_files == 10) {
        printf("Error: No more space for files.\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void open_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File %s opened.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

void close_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File %s closed.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

void write_to_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcat(files[i].content, content);
            files[i].size += strlen(content);
            printf("Content written to file %s.\n", name);
            return;
        }
    }
    printf("File not found.\n");
}

void read_from_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Content of file %s:\n%s", name, files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    create_file("test.txt");
    open_file("test.txt");
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    close_file("test.txt");

    return 0;
}