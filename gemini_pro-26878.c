//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *data;
    struct node *left;
    struct node *right;
} node;

node *parseTree(char *str) {
    if (*str == '\0') {
        return NULL;
    }

    node *root = malloc(sizeof(node));
    root->data = malloc(strlen(str) + 1);
    strcpy(root->data, str);

    if (*str == '(') {
        str++;
        root->left = parseTree(str);
        if (*str == ',') {
            str++;
            root->right = parseTree(str);
        }
        if (*str == ')') {
            str++;
        }
    }

    return root;
}

void printTree(node *root) {
    if (root == NULL) {
        return;
    }

    printf("%s", root->data);

    if (root->left != NULL) {
        printf(" (");
        printTree(root->left);
        printf(",");
    }

    if (root->right != NULL) {
        printTree(root->right);
        printf(")");
    }
}

void freeTree(node *root) {
    if (root == NULL) {
        return;
    }

    free(root->data);
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    char *str = "(a,(b,c),d),(e,f)";
    node *root = parseTree(str);
    printTree(root);
    freeTree(root);
    return 0;
}