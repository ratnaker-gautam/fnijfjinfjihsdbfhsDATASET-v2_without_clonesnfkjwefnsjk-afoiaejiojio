//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in the binary search tree
struct node {
    char *name;    // Name of the character
    char *hobby;   // Hobby of the character
    struct node *left;  // Left child node
    struct node *right; // Right child node
};

// Function to create a new node
struct node *new_node(char *name, char *hobby) {
    struct node *node = malloc(sizeof(struct node));
    node->name = name;
    node->hobby = hobby;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to insert a new node into the binary search tree
void insert_node(struct node **root_ref, char *name, char *hobby) {
    struct node *root = *root_ref;
    struct node *current = root;

    // Search for the appropriate location to insert the new node
    while (current != NULL) {
        if (strcmp(current->name, name) < 0) {
            if (current->left == NULL) {
                current->left = new_node(name, hobby);
                break;
            } else {
                insert_node(&current->left, name, hobby);
                break;
            }
        } else if (strcmp(current->name, name) > 0) {
            if (current->right == NULL) {
                current->right = new_node(name, hobby);
                break;
            } else {
                insert_node(&current->right, name, hobby);
                break;
            }
        }
        current = current->left != NULL ? current->left : current->right;
    }
}

// Function to search for a node in the binary search tree
struct node *search_node(struct node *root, char *name) {
    struct node *current = root;

    // Search for the appropriate location to insert the new node
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        } else if (strcmp(current->name, name) < 0) {
            current = current->left != NULL ? current->left : current->right;
        } else {
            current = current->right != NULL ? current->right : current->left;
        }
    }
    return NULL;
}

// Function to print all the nodes in the binary search tree
void print_tree(struct node *root) {
    if (root != NULL) {
        print_tree(root->left);
        printf("%s likes %s\n", root->name, root->hobby);
        print_tree(root->right);
    }
}

int main() {
    struct node *root = NULL;

    // Insert nodes into the binary search tree
    insert_node(&root, "Harry", "Quidditch");
    insert_node(&root, "Hermione", "Reading");
    insert_node(&root, "Ron", "Wizarding chess");
    insert_node(&root, "Draco", "Fly fishing");
    insert_node(&root, "Neville", "Herbology");

    // Search for nodes in the binary search tree
    struct node *harry = search_node(root, "Harry");
    struct node *hermione = search_node(root, "Hermione");
    struct node *ron = search_node(root, "Ron");

    // Print all the nodes in the binary search tree
    print_tree(root);

    return 0;
}