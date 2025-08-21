//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Node structure for XML tree
typedef struct node {
    char *name;
    char *value;
    struct node *child;
    struct node *next;
} Node;

// Function prototypes
Node *create_node(char *name, char *value);
Node *add_child(Node *parent, Node *child);
void print_node(Node *node, int depth);

int main() {
    FILE *file;
    char buffer[1024];
    Node *root = NULL;

    // Open XML file
    file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Parse XML data
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        char *token = strtok(buffer, "< >");
        while (token!= NULL) {
            if (root == NULL) {
                root = create_node(token, "");
            } else {
                Node *parent = root;
                while (parent->child!= NULL) {
                    parent = parent->child;
                }
                parent->child = create_node(token, "");
            }
            token = strtok(NULL, "< >");
        }
    }

    // Print XML tree
    print_node(root, 0);

    // Close file
    fclose(file);

    return 0;
}

// Create a new node with given name and value
Node *create_node(char *name, char *value) {
    Node *node = (Node *) malloc(sizeof(Node));
    node->name = strdup(name);
    node->value = strdup(value);
    node->child = NULL;
    node->next = NULL;
    return node;
}

// Add a child node to the given parent node
Node *add_child(Node *parent, Node *child) {
    if (parent->child == NULL) {
        parent->child = child;
    } else {
        Node *curr_child = parent->child;
        while (curr_child->next!= NULL) {
            curr_child = curr_child->next;
        }
        curr_child->next = child;
    }
    return parent;
}

// Print a node with given depth
void print_node(Node *node, int depth) {
    if (node == NULL) {
        return;
    }
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("%s (%s)\n", node->name, node->value);
    Node *child = node->child;
    while (child!= NULL) {
        print_node(child, depth + 1);
        child = child->next;
    }
}