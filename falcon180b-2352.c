//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(file_system[num_files].name, name);
    file_system[num_files].size = size;
    file_system[num_files].is_deleted = 0;
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_deleted = 1;
            printf("File '%s' deleted.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    printf("File system contents:\n");
    printf("----------------------\n");

    int i;
    for (i = 0; i < num_files; i++) {
        if (file_system[i].is_deleted == 0) {
            printf("%s (%d bytes)\n", file_system[i].name, file_system[i].size);
        }
    }
}

int main() {
    create_file("example.txt", 10);
    create_file("another_file.txt", 20);
    list_files();

    delete_file("example.txt");
    list_files();

    return 0;
}