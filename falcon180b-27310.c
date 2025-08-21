//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    int is_deleted;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void create_file(char* file_name, int file_size) {
    for (int i = 0; i < num_files; i++) {
        if (file_system[i].is_deleted) {
            strcpy(file_system[i].file_name, file_name);
            file_system[i].file_size = file_size;
            file_system[i].is_deleted = 0;
            num_files++;
            printf("File created successfully.\n");
            return;
        }
    }
    printf("File system is full.\n");
}

void delete_file(char* file_name) {
    for (int i = 0; i < num_files; i++) {
        if (!strcmp(file_system[i].file_name, file_name)) {
            file_system[i].is_deleted = 1;
            printf("File deleted successfully.\n");
            return;
        }
    }
    printf("File not found.\n");
}

void list_files() {
    printf("File Name\tSize\tDeleted\n");
    for (int i = 0; i < num_files; i++) {
        if (!file_system[i].is_deleted) {
            printf("%s\t%d\tno\n", file_system[i].file_name, file_system[i].file_size);
        }
    }
}

int main() {
    create_file("test.txt", 10);
    create_file("example.txt", 20);
    list_files();
    delete_file("test.txt");
    list_files();
    return 0;
}