//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: shocked
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char* name;
    int size;
    struct node* parent;
    struct node* children;
    struct node* next;
} node;

node* root;

void create_filesystem() {
    root = (node*)malloc(sizeof(node));
    root->name = "root";
    root->size = 0;
    root->parent = NULL;
    root->children = NULL;
    root->next = NULL;
}

void add_directory(node* parent, char* name) {
    node* new_directory = (node*)malloc(sizeof(node));
    new_directory->name = name;
    new_directory->size = 0;
    new_directory->parent = parent;
    new_directory->children = NULL;
    new_directory->next = NULL;

    if (parent->children == NULL) {
        parent->children = new_directory;
    } else {
        node* temp = parent->children;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_directory;
    }
}

void add_file(node* parent, char* name, int size) {
    node* new_file = (node*)malloc(sizeof(node));
    new_file->name = name;
    new_file->size = size;
    new_file->parent = parent;
    new_file->children = NULL;
    new_file->next = NULL;

    if (parent->children == NULL) {
        parent->children = new_file;
    } else {
        node* temp = parent->children;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_file;
    }
}

void print_filesystem(node* current) {
    printf("%s\n", current->name);
    if (current->children != NULL) {
        node* temp = current->children;
        while (temp != NULL) {
            print_filesystem(temp);
            temp = temp->next;
        }
    }
}

int main() {
    create_filesystem();

    add_directory(root, "bin");
    add_directory(root, "etc");
    add_directory(root, "home");

    add_file(root, "README.txt", 100);

    add_directory(root->children->next, "bin");
    add_file(root->children->next->children, "ls", 10);
    add_file(root->children->next->children, "mkdir", 10);
    add_file(root->children->next->children, "rmdir", 10);

    add_directory(root->children->next->next, "etc");
    add_file(root->children->next->next->children, "passwd", 100);
    add_file(root->children->next->next->children, "shadow", 100);

    add_directory(root->children->next->next->next, "home");
    add_directory(root->children->next->next->next->children, "user1");
    add_file(root->children->next->next->next->children->children, "profile", 100);
    add_file(root->children->next->next->next->children->children, "bash_history", 100);

    print_filesystem(root);

    return 0;
}