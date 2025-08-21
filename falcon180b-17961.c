//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 1000

struct file {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_SIZE];
    int size;
};

struct directory {
    struct file files[MAX_FILE_NAME];
    int num_files;
};

void create_file(struct directory *dir, char *name, char *content) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }
    strcpy(dir->files[dir->num_files].name, name);
    strcpy(dir->files[dir->num_files].content, content);
    dir->files[dir->num_files].size = strlen(content);
    dir->num_files++;
}

void delete_file(struct directory *dir, char *name) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            dir->num_files--;
            memmove(&dir->files[i], &dir->files[i+1], sizeof(struct file) * (dir->num_files - i));
            break;
        }
    }
}

void list_files(struct directory *dir) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    struct directory root;
    root.num_files = 0;
    create_file(&root, "test.txt", "Hello, world!");
    list_files(&root);
    delete_file(&root, "test.txt");
    list_files(&root);
    return 0;
}