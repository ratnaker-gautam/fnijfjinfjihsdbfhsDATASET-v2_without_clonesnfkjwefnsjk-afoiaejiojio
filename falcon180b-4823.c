//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

// Node structure definition
typedef struct node {
    char data[MAX_STRING_LENGTH];
    int count;
    struct node* left;
    struct node* right;
} node_t;

// Function prototypes
node_t* create_node(char* data);
void insert_data(node_t* root, char* data);
void print_tree(node_t* root);

int main() {
    // Create root node
    node_t* root = NULL;

    // Insert sample data
    insert_data(root, "apple");
    insert_data(root, "banana");
    insert_data(root, "cherry");
    insert_data(root, "date");
    insert_data(root, "elderberry");

    // Print the binary search tree
    printf("Binary Search Tree:\n");
    print_tree(root);

    return 0;
}

// Create a new node with the given data
node_t* create_node(char* data) {
    node_t* new_node = (node_t*) malloc(sizeof(node_t));

    if (new_node == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    strcpy(new_node->data, data);
    new_node->count = 1;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}

// Insert data into the tree
void insert_data(node_t* root, char* data) {
    if (root == NULL) {
        root = create_node(data);
    } else if (strcmp(root->data, data) > 0) {
        insert_data(root->left, data);
    } else if (strcmp(root->data, data) < 0) {
        insert_data(root->right, data);
    } else {
        root->count++;
    }
}

// Print the binary search tree
void print_tree(node_t* root) {
    if (root == NULL) {
        return;
    }

    print_tree(root->left);

    printf("%s (%d)\n", root->data, root->count);

    print_tree(root->right);
}