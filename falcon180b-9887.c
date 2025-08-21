//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_NAME_LENGTH];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_files--;
            break;
        }
    }
}

void write_to_file(char* name, char* data) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            break;
        }
    }
}

void read_from_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].data);
            break;
        }
    }
}

int main() {
    create_file("hello.txt", 10);
    create_file("world.txt", 5);
    write_to_file("hello.txt", "Hello World!");
    write_to_file("world.txt", "Ada Lovelace");
    read_from_file("hello.txt");
    read_from_file("world.txt");
    delete_file("hello.txt");
    delete_file("world.txt");
    return 0;
}