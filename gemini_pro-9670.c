//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *key;
    int value;
    struct node *left;
    struct node *right;
} node;

node *create_node(char *key, int value) {
    node *new_node = malloc(sizeof(node));
    new_node->key = malloc(strlen(key) + 1);
    strcpy(new_node->key, key);
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void insert_node(node **root, char *key, int value) {
    if (*root == NULL) {
        *root = create_node(key, value);
    } else if (strcmp(key, (*root)->key) < 0) {
        insert_node(&(*root)->left, key, value);
    } else if (strcmp(key, (*root)->key) > 0) {
        insert_node(&(*root)->right, key, value);
    }
}

int search_node(node *root, char *key) {
    if (root == NULL) {
        return -1;
    } else if (strcmp(key, root->key) == 0) {
        return root->value;
    } else if (strcmp(key, root->key) < 0) {
        return search_node(root->left, key);
    } else {
        return search_node(root->right, key);
    }
}

void destroy_node(node *root) {
    if (root == NULL) {
        return;
    }
    destroy_node(root->left);
    destroy_node(root->right);
    free(root->key);
    free(root);
}

int main() {
    node *root = NULL;
    insert_node(&root, "apple", 1);
    insert_node(&root, "banana", 2);
    insert_node(&root, "cherry", 3);
    printf("%d\n", search_node(root, "apple"));
    printf("%d\n", search_node(root, "banana"));
    printf("%d\n", search_node(root, "cherry"));
    destroy_node(root);
    return 0;
}