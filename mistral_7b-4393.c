//MISTRAL-7B DATASET v1.0 Category: Binary search trees ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char key[32];
    struct Node *left, *right;
} Node;

Node* newNode(const char *key) {
    Node *node = (Node*) malloc(sizeof(Node));
    strcpy(node->key, key);
    node->left = node->right = NULL;
    return node;
}

Node* insert(Node *root, const char *key) {
    if (root == NULL)
        return newNode(key);

    if (strcmp(key, root->key) < 0)
        root->left = insert(root->left, key);
    else if (strcmp(key, root->key) > 0)
        root->right = insert(root->right, key);

    return root;
}

void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%s ", root->key);
        inorder(root->right);
    }
}

int main() {
    Node *root = NULL;

    root = insert(root, "apple");
    root = insert(root, "banana");
    root = insert(root, "cherry");
    root = insert(root, "date");
    root = insert(root, "elderberry");
    root = insert(root, "fig");
    root = insert(root, "grape");
    root = insert(root, "honeydew");
    root = insert(root, "indian gooseberry");
    root = insert(root, "jackfruit");

    printf("Inorder traversal: ");
    inorder(root);

    return 0;
}