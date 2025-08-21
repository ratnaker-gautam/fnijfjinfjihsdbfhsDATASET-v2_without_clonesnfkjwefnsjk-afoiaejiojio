//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int is_deleted;
} File;

File file_system[MAX_FILES];
int num_files;

void init_file_system() {
    num_files = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_deleted = 1;
    }
}

int find_empty_slot() {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_deleted) {
            return i;
        }
    }
    return -1;
}

void create_file(char *name, int size) {
    int slot = find_empty_slot();
    if (slot == -1) {
        printf("No space left on device\n");
        return;
    }
    strcpy(file_system[slot].name, name);
    file_system[slot].size = size;
    file_system[slot].is_deleted = 0;
    num_files++;
}

void delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (!file_system[i].is_deleted && strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_deleted = 1;
            printf("File %s deleted\n", name);
            return;
        }
    }
    printf("File not found\n");
}

void list_files() {
    printf("Files:\n");
    for (int i = 0; i < num_files; i++) {
        if (!file_system[i].is_deleted) {
            printf("%s (%d bytes)\n", file_system[i].name, file_system[i].size);
        }
    }
}

int main() {
    init_file_system();
    create_file("hello.txt", 10);
    create_file("world.txt", 20);
    list_files();
    delete_file("hello.txt");
    list_files();
    return 0;
}