//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE_SIZE 100
#define MAX_TREE_SIZE 1000

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

typedef struct Tree {
    Node *root;
} Tree;

void insert(Tree *tree, int key);
Node* search(Tree *tree, int key);
void print(Tree *tree);

int main() {
    Tree *tree = (Tree *)malloc(sizeof(Tree));
    tree->root = NULL;

    insert(tree, 5);
    insert(tree, 2);
    insert(tree, 8);
    insert(tree, 3);
    insert(tree, 1);
    insert(tree, 6);
    insert(tree, 4);

    print(tree);

    Node* node = search(tree, 3);
    if (node != NULL) {
        printf("Found node with key %d\n", node->key);
    } else {
        printf("Key not found\n");
    }

    return 0;
}

void insert(Tree *tree, int key) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (tree->root == NULL) {
        tree->root = new_node;
    } else {
        insert_node(tree, new_node, tree->root);
    }
}

void insert_node(Tree *tree, Node* new_node, Node* current) {
    if (current->key > new_node->key) {
        current->right = new_node;
    } else if (current->key < new_node->key) {
        current->left = new_node;
    } else {
        // Key already exists, do nothing
        return;
    }

    if (current->left == NULL && current->right == NULL) {
        current = new_node;
    }
}

Node* search(Tree *tree, int key) {
    Node* current = tree->root;

    while (current != NULL) {
        if (current->key == key) {
            return current;
        } else if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        }
    }

    return NULL;
}

void print(Tree *tree) {
    Node* current = tree->root;

    while (current != NULL) {
        printf("%d ", current->key);
        current = current->left;
    }

    printf("\n");
}