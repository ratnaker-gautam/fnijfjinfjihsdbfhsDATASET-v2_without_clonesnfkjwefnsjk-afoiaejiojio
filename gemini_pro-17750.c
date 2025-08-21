//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// paranoia: added guards for NULL and empty strings
#define assert_non_null(x)   assert(x != NULL)
#define assert_non_empty(x) assert(strlen(x) > 0)

typedef struct Node {
    char *key;
    struct Node *left;
    struct Node *right;
} Node;

Node *create_node(char *key) {
    assert_non_empty(key);
    Node *node = malloc(sizeof(Node));
    assert(node != NULL);
    node->key = strdup(key);
    assert(node->key != NULL);
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert_node(Node **root, char *key) {
    assert_non_null(root);
    assert_non_empty(key);

    if (*root == NULL) {
        *root = create_node(key);
        return;
    }

    if (strcmp(key, (*root)->key) < 0) {
        insert_node(&(*root)->left, key);
    } else if (strcmp(key, (*root)->key) > 0) {
        insert_node(&(*root)->right, key);
    }
}

Node *search_node(Node *root, char *key) {
    assert_non_null(root);
    assert_non_empty(key);

    if (strcmp(key, root->key) == 0) {
        return root;
    }

    if (strcmp(key, root->key) < 0) {
        return search_node(root->left, key);
    } else if (strcmp(key, root->key) > 0) {
        return search_node(root->right, key);
    }

    return NULL;
}

void free_tree(Node *root) {
    assert_non_null(root);

    if (root->left != NULL) {
        free_tree(root->left);
    }

    if (root->right != NULL) {
        free_tree(root->right);
    }

    free(root->key);
    free(root);
}

int main() {
    // paranoia: using pointer to root to avoid errors with NULL
    Node *root = NULL;

    insert_node(&root, "apple");
    insert_node(&root, "banana");
    insert_node(&root, "cherry");
    insert_node(&root, "dog");
    insert_node(&root, "elephant");

    // paranoia: checking for NULL
    if (search_node(root, "apple") != NULL) {
        printf("Found apple\n");
    }

    if (search_node(root, "zebra") == NULL) {
        printf("Zebra not found\n");
    }

    free_tree(root);
    return 0;
}