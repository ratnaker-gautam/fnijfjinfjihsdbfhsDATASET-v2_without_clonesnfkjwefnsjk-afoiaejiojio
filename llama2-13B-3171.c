//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Definition of a node in the HTML tree
typedef struct node {
    char *name;        // name of the element (e.g. "p", "div", etc.)
    struct node *children;  // list of child nodes
    struct node *next;    // next sibling node
} Node;

// Function to create a new node
Node *new_node(char *name) {
    Node *n = malloc(sizeof(struct node));
    n->name = name;
    n->children = NULL;
    n->next = NULL;
    return n;
}

// Function to traverse the HTML tree and pretty print it
void pretty_print(Node *root) {
    if (root == NULL) {
        return;
    }

    // Recursive function to pretty print the tree
    pretty_print_rec(root);
}

// Recursive function to pretty print the tree
void pretty_print_rec(Node *root) {
    // Print the current node
    printf("%s ", root->name);

    // If the current node has children, recursively pretty print them
    if (root->children != NULL) {
        pretty_print_rec(root->children);
    }

    // Print a newline character
    printf("\n");

    // If the current node has a next sibling, recursively pretty print it
    if (root->next != NULL) {
        pretty_print_rec(root->next);
    }
}

int main() {
    // Create a sample HTML tree
    Node *root = new_node("html");
    Node *body = new_node("body");
    Node *p = new_node("p");
    Node *em = new_node("em");
    Node *strong = new_node("strong");

    root->children = &body;
    body->children = &p;
    p->children = &em;
    em->children = &strong;
    strong->next = NULL;

    // Pretty print the HTML tree
    pretty_print(root);

    return 0;
}