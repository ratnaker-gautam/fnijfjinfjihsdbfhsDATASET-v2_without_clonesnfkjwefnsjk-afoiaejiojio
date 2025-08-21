//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int num;
    int factorial;
    struct Node *left;
    struct Node *right;
} Node;

Node* newNode(int num) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->num = num;
    newNode->factorial = 1;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void factorialTreeBuild(Node **root, int num) {
    if (*root == NULL) {
        *root = newNode(num);
        return;
    }

    if (num < (*root)->num)
        factorialTreeBuild(&(*root)->left, num);
    else
        factorialTreeBuild(&(*root)->right, num);

    calculateFactorial(*root);
}

void calculateFactorial(Node *node) {
    if (node->left != NULL)
        calculateFactorial(node->left);

    node->factorial *= node->left->factorial;

    if (node->right != NULL)
        calculateFactorial(node->right);
}

void printFactorialTree(Node *root) {
    if (root != NULL) {
        printf("%d: %d\n", root->num, root->factorial);
        printFactorialTree(root->left);
        printFactorialTree(root->right);
    }
}

int main() {
    int num;
    Node *root = NULL;

    printf("Enter a number: ");
    scanf("%d", &num);

    factorialTreeBuild(&root, num);
    printFactorialTree(root);

    free(root);

    return 0;
}