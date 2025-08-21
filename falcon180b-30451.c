//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 32
#define MAX_NUM_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

File files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char *name, int size) {
    if (num_files >= MAX_NUM_FILES) {
        printf("Error: too many files.\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void write_file(char *name, char *data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            return;
        }
    }
    printf("Error: file not found.\n");
}

void read_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].data);
            return;
        }
    }
    printf("Error: file not found.\n");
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

void list_files() {
    int i;
    printf("Files:\n");
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("data.txt", 10);
    write_file("data.txt", "Hello, world!");
    list_files();
    read_file("data.txt");
    delete_file("data.txt");
    list_files();
    return 0;
}