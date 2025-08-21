//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char content[MAX_FILE_SIZE];
} File;

File files[MAX_FILES];
int num_files;

void create_file(char* name, int size) {
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    files[num_files].content[0] = '\0';
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, '\0', MAX_FILE_SIZE);
            num_files--;
            break;
        }
    }
}

void read_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File content:\n%s\n", files[i].content);
            return;
        }
    }
    printf("File not found.\n");
}

void write_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    create_file("test.txt", 50);
    write_file("test.txt", "This is a test file.");
    read_file("test.txt");
    delete_file("test.txt");
    return 0;
}