//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct node {
    char *name;
    int size;
    struct node *next;
} node;

typedef struct directory {
    char *name;
    struct node *root;
} directory;

void print_tree(directory *root) {
    node *current = root->root;
    while (current != NULL) {
        printf("%s (%d)\n", current->name, current->size);
        current = current->next;
    }
}

void add_file(directory *root, char *name, int size) {
    node *new_file = malloc(sizeof(node));
    new_file->name = malloc(strlen(name) + 1);
    strcpy(new_file->name, name);
    new_file->size = size;
    new_file->next = NULL;

    if (root->root == NULL) {
        root->root = new_file;
    } else {
        node *current = root->root;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_file;
    }
}

void delete_file(directory *root, char *name) {
    node *current = root->root;
    node *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            if (previous == NULL) {
                root->root = current->next;
            } else {
                previous->next = current->next;
            }
            free(current->name);
            free(current);
            break;
        }
        previous = current;
        current = current->next;
    }
}

int main() {
    directory *root = malloc(sizeof(directory));
    root->name = malloc(strlen("root") + 1);
    strcpy(root->name, "root");
    root->root = NULL;

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char *name = malloc(rand() % 10 + 5);
        for (int j = 0; j < rand() % 10 + 5; j++) {
            name[j] = 'a' + rand() % 26;
        }
        name[rand() % 10 + 5] = '\0';
        int size = rand() % 100 + 1;
        add_file(root, name, size);
    }

    print_tree(root);

    delete_file(root, "a");

    print_tree(root);

    return 0;
}