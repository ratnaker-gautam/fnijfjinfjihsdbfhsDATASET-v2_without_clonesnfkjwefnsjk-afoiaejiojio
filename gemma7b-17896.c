//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define an XML node structure
typedef struct Node {
    char *name;
    struct Node *child;
    struct Node *sibling;
} Node;

// Function to parse XML data
void parseXML(char *data) {
    // Create an XML node
    Node *root = malloc(sizeof(Node));
    root->name = NULL;
    root->child = NULL;
    root->sibling = NULL;

    // Traverse the XML data
    char *ptr = data;
    while (ptr) {
        // Find the opening tag
        char *tag = strstr(ptr, "<");

        // Find the closing tag
        char *closeTag = strstr(ptr, ">");

        // If there is an opening tag, create a new node
        if (tag) {
            Node *newNode = malloc(sizeof(Node));
            newNode->name = strdup(tag + 1);
            newNode->child = NULL;
            newNode->sibling = NULL;

            // If the root node is NULL, make it the root node
            if (root->name == NULL) {
                root = newNode;
            } else {
                // Otherwise, add the new node to the sibling list
                newNode->sibling = root->child;
                root->child = newNode;
            }
        }

        // Move to the next pointer
        ptr = closeTag + 1;
    }

    // Print the XML data
    printXML(root);
}

// Function to print XML data
void printXML(Node *node) {
    printf("%s\n", node->name);

    // Traverse the child nodes
    if (node->child) {
        printXML(node->child);
    }

    // Traverse the sibling nodes
    if (node->sibling) {
        printXML(node->sibling);
    }
}

int main() {
    char *data = "<root><child1>Hello, world!</child1><child2>Goodbye, world!</child2></root>";

    parseXML(data);

    return 0;
}