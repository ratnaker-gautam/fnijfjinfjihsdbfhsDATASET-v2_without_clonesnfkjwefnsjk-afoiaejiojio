//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct File {
    char name[100];
    int is_file;
    struct File *parent;
    struct File *next;
} File;

void create_file(File *parent, const char *filename) {
    File *new_file = (File *)malloc(sizeof(File));
    strcpy(new_file->name, filename);
    new_file->is_file = 1;
    new_file->parent = parent;
    new_file->next = parent->next;
    parent->next = new_file;
}

void create_directory(File *parent, const char *dirname) {
    File *new_dir = (File *)malloc(sizeof(File));
    strcpy(new_dir->name, dirname);
    new_dir->is_file = 0;
    new_dir->parent = parent;
    new_dir->next = parent->next;
    parent->next = new_dir;
}

void print_directory(File *root) {
    File *current = root->next;
    while (current != NULL) {
        if (current->is_file) {
            printf("%s -> File\n", current->name);
        } else {
            printf("%s -> Directory:\n", current->name);
            print_directory(current);
        }
        current = current->next;
    }
}

int main() {
    File root;
    strcpy(root.name, "root");
    root.is_file = 0;
    root.next = NULL;

    create_directory(&root, "home");
    create_directory(&root, "users");

    create_directory(root.next, "home");
    create_directory(root.next, "users");
    create_directory(root.next->next, "john_doe");

    create_file(root.next->next->next, "file1.txt");
    create_file(root.next->next->next, "file2.txt");

    print_directory(&root);

    return 0;
}