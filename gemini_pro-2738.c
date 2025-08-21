//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: scalable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LEN 64

struct Node {
    char name[MAX_NAME_LEN];
    int age;
    struct Node *left;
    struct Node *right;
};

struct Node *create_node(char *name, int age) {
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        return NULL;
    }
    strcpy(node->name, name);
    node->age = age;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert(struct Node **root, char *name, int age) {
    if (*root == NULL) {
        *root = create_node(name, age);
        return;
    }
    if (strcmp(name, (*root)->name) < 0) {
        insert(&(*root)->left, name, age);
    } else {
        insert(&(*root)->right, name, age);
    }
}

struct Node *search(struct Node *root, char *name) {
    if (root == NULL) {
        return NULL;
    }
    if (strcmp(name, root->name) == 0) {
        return root;
    } else if (strcmp(name, root->name) < 0) {
        return search(root->left, name);
    } else {
        return search(root->right, name);
    }
}

void print_tree(struct Node *root) {
    if (root == NULL) {
        return;
    }
    print_tree(root->left);
    printf("%s (%d)\n", root->name, root->age);
    print_tree(root->right);
}

void free_tree(struct Node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main() {
    struct Node *root = NULL;

    insert(&root, "John", 30);
    insert(&root, "Mary", 25);
    insert(&root, "Bob", 40);
    insert(&root, "Alice", 20);
    insert(&root, "Tom", 35);

    print_tree(root);

    struct Node *node = search(root, "Bob");
    if (node != NULL) {
        printf("Found %s (%d)\n", node->name, node->age);
    } else {
        printf("Not found\n");
    }

    free_tree(root);

    return 0;
}