//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 1024
#define MAX_DEPTH 5

typedef struct node {
    int value;
    struct node *left, *right;
} node_t;

node_t* build_tree(char* log_str) {
    node_t* root = NULL;
    char* token = strtok(log_str, " ");
    while (token != NULL) {
        int value = atoi(token);
        if (root == NULL) {
            root = (node_t*) malloc(sizeof(node_t));
            root->value = value;
        } else {
            if (value > 0) {
                root->left = build_tree(token);
            } else {
                root->right = build_tree(token);
            }
        }
        token = strtok(NULL, " ");
    }
    return root;
}

void traverse(node_t* root) {
    if (root == NULL) {
        return;
    }
    int depth = 1;
    traverse(root->left);
    printf("%d ", root->value);
    for (int i = 0; i < depth; i++) {
        putchar(' ');
    }
    traverse(root->right);
}

int main() {
    char log_str[] = "2 3 1 4 2 1";
    node_t* root = build_tree(log_str);
    traverse(root);
    return 0;
}