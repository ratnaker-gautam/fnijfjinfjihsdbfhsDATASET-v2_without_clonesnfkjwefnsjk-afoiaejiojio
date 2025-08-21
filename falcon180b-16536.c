//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

struct file {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
};

struct directory {
    struct file files[MAX_FILES];
    int num_files;
};

void create_file(struct directory* dir, char* name, int size) {
    struct file* file = &dir->files[dir->num_files++];
    strcpy(file->name, name);
    file->size = size;
}

void delete_file(struct directory* dir, char* name) {
    for (int i = 0; i < dir->num_files; i++) {
        struct file* file = &dir->files[i];
        if (strcmp(file->name, name) == 0) {
            memset(file, 0, sizeof(struct file));
            dir->num_files--;
            return;
        }
    }
}

void rename_file(struct directory* dir, char* old_name, char* new_name) {
    for (int i = 0; i < dir->num_files; i++) {
        struct file* file = &dir->files[i];
        if (strcmp(file->name, old_name) == 0) {
            strcpy(file->name, new_name);
            return;
        }
    }
}

void list_files(struct directory* dir) {
    for (int i = 0; i < dir->num_files; i++) {
        struct file* file = &dir->files[i];
        printf("%s (%d bytes)\n", file->name, file->size);
    }
}

int main() {
    struct directory root = {0};
    create_file(&root, "test.txt", 10);
    list_files(&root);
    rename_file(&root, "test.txt", "new.txt");
    list_files(&root);
    delete_file(&root, "new.txt");
    list_files(&root);
    return 0;
}