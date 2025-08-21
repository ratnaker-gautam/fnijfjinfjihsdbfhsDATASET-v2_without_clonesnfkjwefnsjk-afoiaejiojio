//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH 100
#define MAX_FILES 10

struct directory {
    char name[MAX_PATH];
    struct directory* children[MAX_FILES];
    int num_children;
};

struct file {
    char name[MAX_PATH];
    struct file* next;
};

int main() {
    struct directory* root = malloc(sizeof(struct directory));
    root->name[0] = '\0';
    root->num_children = 0;

    struct file* file1 = malloc(sizeof(struct file));
    strcpy(file1->name, "file1.txt");
    file1->next = NULL;

    struct file* file2 = malloc(sizeof(struct file));
    strcpy(file2->name, "file2.txt");
    file2->next = NULL;

    struct file* files[2] = {file1, file2};

    root->children[0] = files[0];
    root->children[1] = files[1];

    printf("Directory tree: \n");
    print_directory(root);

    return 0;
}

void print_directory(struct directory* dir) {
    if (dir->num_children > 0) {
        printf("%s\n", dir->name);
        for (int i = 0; i < dir->num_children; i++) {
            print_directory(dir->children[i]);
        }
    }
}