//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node {
    char data;
    struct Node *left;
    struct Node *right;
} Node;

void printTree(Node* node, int level) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < level; i++) {
        printf("  ");
    }

    printf("%c\n", node->data);

    printTree(node->left, level + 1);
    printTree(node->right, level + 1);
}

Node* createNode(char data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* buildTree(char* str) {
    Node* root = NULL;
    Node* current = NULL;
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        char c = str[i];

        if (c == '(') {
            current = createNode(c);
            if (root == NULL) {
                root = current;
            } else {
                current->left = current;
                current = current->left;
            }
        } else if (c == ')' && current != NULL) {
            current->right = createNode(c);
            current = current->right;
        } else if (c != ' ') {
            if (current == NULL) {
                current = createNode(c);
                root = current;
            } else {
                current->left = createNode(c);
                current = current->left;
            }
        }
    }

    return root;
}

int main() {
    char str[] = "((a)(b(c)d)(e)f)";
    Node* tree = buildTree(str);
    printTree(tree, 0);
    free(tree);
    return 0;
}