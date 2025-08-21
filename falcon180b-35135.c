//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node {
    char *word;
    int count;
    struct node *left;
    struct node *right;
} node;

node *newnode(char *word) {
    node *newnode = (node *)malloc(sizeof(node));
    newnode->word = strdup(word);
    newnode->count = 1;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

void free_tree(node *root) {
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);

    free(root->word);
    free(root);
}

void insert(node **root, char *word) {
    if (*root == NULL) {
        *root = newnode(word);
    } else {
        int cmp = strcmp(word, (*root)->word);
        if (cmp < 0) {
            insert(&(*root)->left, word);
        } else if (cmp > 0) {
            insert(&(*root)->right, word);
        } else {
            (*root)->count++;
        }
    }
}

void print_inorder(node *root) {
    if (root == NULL) {
        return;
    }

    print_inorder(root->left);
    printf("%s (%d)\n", root->word, root->count);
    print_inorder(root->right);
}

int main() {
    char input[100];
    node *root = NULL;

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *word = strtok(input, " \t\n\r\f\v");
        while (word!= NULL) {
            insert(&root, word);
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    print_inorder(root);

    free_tree(root);
    return 0;
}