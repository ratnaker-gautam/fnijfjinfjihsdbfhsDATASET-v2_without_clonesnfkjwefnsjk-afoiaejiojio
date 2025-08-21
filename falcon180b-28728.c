//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_SIZE 64
#define MAX_FILE_SIZE 1024
#define NUM_FILES 10

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char contents[MAX_FILE_SIZE];
    int size;
} File;

File files[NUM_FILES];
int num_files = 0;

void create_file(char* name, char* contents) {
    if (num_files >= NUM_FILES) {
        printf("Error: Maximum number of files reached\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].contents, contents);
    files[num_files].size = strlen(contents);
    num_files++;
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s:\n%s", files[i].name, files[i].contents);
            return;
        }
    }

    printf("Error: File not found\n");
}

void write_file(char* name, char* contents) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].contents, contents);
            files[i].size = strlen(contents);
            return;
        }
    }

    printf("Error: File not found\n");
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            return;
        }
    }

    printf("Error: File not found\n");
}

int main() {
    create_file("test.txt", "This is a test file.");
    read_file("test.txt");
    write_file("test.txt", "This is an updated test file.");
    read_file("test.txt");
    delete_file("test.txt");
    read_file("test.txt");

    return 0;
}