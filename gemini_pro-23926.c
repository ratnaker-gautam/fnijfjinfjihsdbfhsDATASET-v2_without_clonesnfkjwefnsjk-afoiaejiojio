//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node represents an entry in the phone book
typedef struct Node {
    char *name;
    char *number;
    struct Node *left;
    struct Node *right;
} Node;

// Insert a new entry into the phone book
Node *insert(Node *root, char *name, char *number) {
    if (root == NULL) {
        Node *new_node = (Node *) malloc(sizeof(Node));
        new_node->name = (char *) malloc(strlen(name) + 1);
        strcpy(new_node->name, name);
        new_node->number = (char *) malloc(strlen(number) + 1);
        strcpy(new_node->number, number);
        new_node->left = NULL;
        new_node->right = NULL;
        return new_node;
    }

    if (strcmp(name, root->name) < 0) {
        root->left = insert(root->left, name, number);
    } else {
        root->right = insert(root->right, name, number);
    }

    return root;
}

// Search for an entry in the phone book
Node *search(Node *root, char *name) {
    if (root == NULL) {
        return NULL;
    }

    if (strcmp(name, root->name) == 0) {
        return root;
    }

    if (strcmp(name, root->name) < 0) {
        return search(root->left, name);
    } else {
        return search(root->right, name);
    }
}

// Print the phone book in order
void print_inorder(Node *root) {
    if (root == NULL) {
        return;
    }

    print_inorder(root->left);
    printf("%s %s\n", root->name, root->number);
    print_inorder(root->right);
}

// Free the memory used by the phone book
void free_tree(Node *root) {
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);
    free(root->name);
    free(root->number);
    free(root);
}

int main() {
    Node *root = NULL;

    // Insert some entries into the phone book
    root = insert(root, "John Doe", "555-1234");
    root = insert(root, "Jane Doe", "555-1235");
    root = insert(root, "Bob Smith", "555-1236");
    root = insert(root, "Alice Johnson", "555-1237");

    // Search for an entry in the phone book
    Node *result = search(root, "John Doe");
    if (result != NULL) {
        printf("Found %s: %s\n", result->name, result->number);
    } else {
        printf("Not found\n");
    }

    // Print the phone book in order
    print_inorder(root);

    // Free the memory used by the phone book
    free_tree(root);

    return 0;
}