//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Forward declarations
struct node;
struct node *parse(const char *str);
void print_html(struct node *root, int indent);
void free_tree(struct node *root);

// A node in the HTML tree
struct node {
    char *tag;
    char *content;
    struct node *parent;
    struct node *children;
    struct node *next;
};

// Parse an HTML string into a tree
struct node *parse(const char *str) {
    struct node *root = NULL;
    struct node *current = NULL;

    int len = strlen(str);
    int i = 0;

    while (i < len) {
        // Skip whitespace
        while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n') {
            i++;
        }

        // Check for the start of a tag
        if (str[i] == '<') {
            // Parse the tag name
            char *tag = malloc(100);
            int j = 0;
            while (str[i] != '>' && str[i] != ' ') {
                tag[j] = str[i];
                j++;
                i++;
            }
            tag[j] = '\0';

            // Create a new node for the tag
            struct node *node = malloc(sizeof(struct node));
            node->tag = tag;
            node->content = NULL;
            node->parent = current;
            node->children = NULL;
            node->next = NULL;

            // If this is the first node, set it as the root
            if (root == NULL) {
                root = node;
            }

            // If there is a current node, add the new node as a child
            else {
                current->children = node;
            }

            // Set the current node to the new node
            current = node;

            // Skip the closing angle bracket
            i++;
        }

        // Check for the end of a tag
        else if (str[i] == '/') {
            // Parse the tag name
            char *tag = malloc(100);
            int j = 0;
            while (str[i] != '>') {
                tag[j] = str[i];
                j++;
                i++;
            }
            tag[j] = '\0';

            // Check if the tag matches the current node's tag
            if (strcmp(tag, current->tag) == 0) {
                // Set the current node to the parent node
                current = current->parent;
            }

            // Skip the closing angle bracket
            i++;
        }

        // Check for the start of content
        else {
            // Parse the content
            char *content = malloc(100);
            int j = 0;
            while (str[i] != '<') {
                content[j] = str[i];
                j++;
                i++;
            }
            content[j] = '\0';

            // Set the current node's content
            current->content = content;
        }
    }

    return root;
}

// Print an HTML tree
void print_html(struct node *root, int indent) {
    for (int i = 0; i < indent; i++) {
        printf(" ");
    }

    printf("%s", root->tag);

    if (root->content != NULL) {
        printf(" %s", root->content);
    }

    printf("\n");

    for (struct node *child = root->children; child != NULL; child = child->next) {
        print_html(child, indent + 2);
    }
}

// Free an HTML tree
void free_tree(struct node *root) {
    if (root == NULL) {
        return;
    }

    free(root->tag);
    free(root->content);
    free_tree(root->children);
    free_tree(root->next);
    free(root);
}

int main() {
    // Parse the HTML string
    struct node *root = parse("<html><head><title>Hello World</title></head><body><h1>Hello World</h1></body></html>");

    // Print the HTML tree
    print_html(root, 0);

    // Free the HTML tree
    free_tree(root);

    return 0;
}