//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LENGTH 1024
#define MAX_DEPTH 10

typedef struct node {
    char *word;
    struct node *left;
    struct node *right;
} Node;

Node *root;

void happy_parsing(char *str) {
    Node *current = NULL;
    Node *parent = NULL;
    char *token = NULL;

    // Create the root node
    root = (Node *)malloc(sizeof(Node));
    root->word = strtok(str, " ");
    root->left = NULL;
    root->right = NULL;

    // Parse the input string
    while (1) {
        // Get the next token
        token = strtok(NULL, " ");

        // Check if the token is a word
        if (token != NULL) {
            // Create a new node for the word
            current = (Node *)malloc(sizeof(Node));
            current->word = token;

            // Add the node to the appropriate child node
            if (strcmp(token, "left") == 0) {
                if (current->left == NULL) {
                    current->left = root;
                } else {
                    current->left = current->left->left;
                }
            } else if (strcmp(token, "right") == 0) {
                if (current->right == NULL) {
                    current->right = root;
                } else {
                    current->right = current->right->right;
                }
            } else {
                // Add the node as a leaf node
                current->left = NULL;
                current->right = NULL;
            }

            // Update the parent node
            if (parent != NULL) {
                parent->right = current;
            } else {
                root = current;
            }

            // Update the current node
            current = current->left;
        } else {
            break;
        }
    }
}

int main() {
    char str[] = "left left left right right";

    happy_parsing(str);

    // Print the parsed tree
    print_tree(root);

    return 0;
}

void print_tree(Node *node) {
    if (node == NULL) {
        return;
    }

    printf("%s ", node->word);

    if (node->left != NULL) {
        print_tree(node->left);
    }

    if (node->right != NULL) {
        print_tree(node->right);
    }

    printf("\n");
}