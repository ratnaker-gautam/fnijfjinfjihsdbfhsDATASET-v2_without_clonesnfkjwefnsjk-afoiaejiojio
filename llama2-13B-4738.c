//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to represent a node in the HTML tree
typedef struct node {
    char *name;    // node name (e.g. "p", "span", etc.)
    struct node *next; // next node in the tree
    struct node *prev; // previous node in the tree
    char *content;  // node content (e.g. "Hello, world!")
} Node;

// Define a function to parse an HTML string and create a node tree
Node *parse_html(const char *html) {
    // Initialize the root node
    Node *root = NULL;

    // Parse the HTML string and create nodes for each tag
    char *token = strtok(html, "<");
    while (token != NULL) {
        // Get the tag name and content
        char *name = token;
        token = strtok(NULL, ">");
        char *content = token;

        // Create a new node for the tag
        Node *node = malloc(sizeof(Node));
        node->name = name;
        node->content = content;

        // Add the node to the tree
        if (root == NULL) {
            root = node;
        } else {
            root->next = node;
            node->prev = root;
            root = node;
        }

        // Recursively parse the node's content
        Node *subtree = parse_html(content);
        if (subtree != NULL) {
            node->next = subtree;
            subtree->prev = node;
        }
    }

    return root;
}

// Define a function to format the node tree into HTML
void format_html(Node *root) {
    // Initialize the output buffer
    char *buffer = malloc(100);
    *buffer = '\0';

    // Traverse the node tree and build the HTML
    traverse_node(root, buffer);

    // Print the formatted HTML
    printf("%s\n", buffer);

    // Free the output buffer
    free(buffer);
}

// Define a function to traverse the node tree and build the HTML
void traverse_node(Node *node, char *buffer) {
    // Check if the node has content
    if (node->content != NULL) {
        // Add the node name and content to the output buffer
        strcat(buffer, "<");
        strcat(buffer, node->name);
        strcat(buffer, ">");
        strcat(buffer, node->content);

        // Recursively traverse the node's content
        traverse_node(node->next, buffer);

        // Add the closing tag to the output buffer
        strcat(buffer, "</");
        strcat(buffer, node->name);
        strcat(buffer, ">");
    }
}

int main() {
    // Parse the HTML string
    Node *root = parse_html("Hello, world!");

    // Format the HTML
    format_html(root);

    return 0;
}