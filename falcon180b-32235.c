//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 20
#define MAX_FILE_DATA_LEN 1000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char data[MAX_FILE_DATA_LEN];
    int size;
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* data, int size) {
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].data, data);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            num_files--;
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void copy_file(char* source_name, char* dest_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, source_name) == 0) {
            strcpy(files[num_files].name, dest_name);
            strcpy(files[num_files].data, files[i].data);
            files[num_files].size = files[i].size;
            num_files++;
            break;
        }
    }
}

void print_files() {
    int i;
    for (i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("test1.txt", "Hello, world!", 13);
    create_file("test2.txt", "This is a test.", 14);
    rename_file("test1.txt", "hello.txt");
    copy_file("test2.txt", "test3.txt");
    delete_file("test2.txt");
    print_files();
    return 0;
}