//MISTRAL-7B DATASET v1.0 Category: Binary search trees ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure definition for a binary search tree node
typedef struct Node {
    int data;
    bool is_leaf;
    struct Node* left;
    struct Node* right;
} Node;

// Function definition for creating a new node
Node* create_node(int data) {
    Node* new_node = (Node*) malloc(sizeof(Node));

    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    new_node->data = data;
    new_node->is_leaf = true;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}

// Function definition for inserting a new node into the tree
Node* insert_node(Node* root, int data) {
    if (root == NULL) {
        root = create_node(data);
        return root;
    }

    if (data < root->data) {
        root->left = insert_node(root->left, data);
    } else {
        root->right = insert_node(root->right, data);
    }

    root->is_leaf = false;
    return root;
}

// Function definition for performing an in-order traversal of the tree and printing the values
void in_order_traversal(Node* node, void (*print_fn)(int)) {
    if (node == NULL) {
        return;
    }

    in_order_traversal(node->left, print_fn);
    print_fn(node->data);
    in_order_traversal(node->right, print_fn);
}

// Function definition for printing an integer value
void print_int(int value) {
    printf("%d ", value);
}

// Main function to create a new tree, insert some values, and then perform an in-order traversal
int main() {
    Node* root = NULL;

    // Insert some values into the tree
    root = insert_node(root, 10);
    root = insert_node(root, 5);
    root = insert_node(root, 15);
    root = insert_node(root, 3);
    root = insert_node(root, 7);
    root = insert_node(root, 12);
    root = insert_node(root, 17);
    root = insert_node(root, 2);

    // Perform an in-order traversal of the tree and print the values
    in_order_traversal(root, print_int);

    printf("\n");

    return 0;
}