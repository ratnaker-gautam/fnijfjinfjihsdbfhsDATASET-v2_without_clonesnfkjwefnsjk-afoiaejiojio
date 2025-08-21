//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1000
#define MAX_KEY 100

typedef struct node {
    int key;
    struct node *left, *right;
} Node;

Node* root;

void insert(int key) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->key = key;
    new_node->left = new_node->right = NULL;

    if (root == NULL) {
        root = new_node;
    } else {
        insert_node(root, new_node);
    }
}

void insert_node(Node** root_ptr, Node* new_node) {
    if (*root_ptr == NULL) {
        *root_ptr = new_node;
    } else if (new_node->key < (*root_ptr)->key) {
        insert_node((*root_ptr)->left, new_node);
    } else {
        insert_node((*root_ptr)->right, new_node);
    }
}

int search(int key) {
    Node* current = root;

    while (current != NULL) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return 1; // found!
        }
    }

    return 0; // not found
}

void print_tree() {
    print_node(root);
}

void print_node(Node* node) {
    if (node == NULL) {
        return;
    }

    printf("%d ", node->key);
    print_node(node->left);
    print_node(node->right);
}

int main() {
    root = NULL;

    insert(5);
    insert(2);
    insert(8);
    insert(3);
    insert(1);
    insert(6);

    print_tree();

    if (search(4)) {
        printf("Found 4!\n");
    } else {
        printf("Not found 4\n");
    }

    return 0;
}