//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_DATA_LENGTH 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char data[MAX_FILE_DATA_LENGTH];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name) {
    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void write_to_file(char* name, char* data, int size) {
    int i;
    for(i = 0; i < num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            strncat(files[i].data, data, size);
            files[i].size += size;
            break;
        }
    }
}

void read_from_file(char* name, char* buffer, int size) {
    int i;
    for(i = 0; i < num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            strncat(buffer, files[i].data, size);
            break;
        }
    }
}

void delete_file(char* name) {
    int i;
    for(i = 0; i < num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, MAX_FILE_DATA_LENGTH);
            strcpy(files[i].name, "");
            files[i].size = 0;
            break;
        }
    }
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!", 13);
    char buffer[MAX_FILE_DATA_LENGTH];
    read_from_file("test.txt", buffer, 13);
    printf("%s\n", buffer);
    delete_file("test.txt");
    return 0;
}