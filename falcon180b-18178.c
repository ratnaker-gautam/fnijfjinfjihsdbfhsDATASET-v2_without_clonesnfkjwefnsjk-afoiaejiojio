//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000000
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char contents[MAX_FILE_SIZE];
    int size;
} file_t;

file_t files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char* name) {
    if(num_files >= MAX_NUM_FILES) {
        printf("Error: Too many files\n");
        return;
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = 0;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            memset(files[i].contents, 0, MAX_FILE_SIZE);
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
            return;
        }
    }
    printf("Error: File not found\n");
}

void write_to_file(char* name, char* contents) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            strcpy(files[i].contents, contents);
            files[i].size = strlen(contents);
            return;
        }
    }
    printf("Error: File not found\n");
}

void read_from_file(char* name) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            printf("%s", files[i].contents);
            return;
        }
    }
    printf("Error: File not found\n");
}

int main() {
    create_file("test.txt");
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    delete_file("test.txt");
    return 0;
}