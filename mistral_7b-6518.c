//MISTRAL-7B DATASET v1.0 Category: Binary search trees ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 100

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

Node *createNode(int key) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->key = key;
    newNode->left = newNode->right = NULL;
    return newNode;
}

Node *insertNode(Node *root, int key) {
    if (root == NULL) {
        root = createNode(key);
    } else if (key < root->key) {
        root->left = insertNode(root->left, key);
    } else if (key > root->key) {
        root->right = insertNode(root->right, key);
    }
    return root;
}

void printInOrder(Node *root) {
    if (root == NULL) {
        return;
    }
    printInOrder(root->left);
    printf("%d ", root->key);
    printInOrder(root->right);
}

void generateRandomNumbers(int *array, int size) {
    int i;
    srand(time(NULL));
    for (i = 0; i < size; i++) {
        array[i] = rand() % MAX;
    }
}

int main() {
    Node *root = NULL;
    int array[MAX], i;

    generateRandomNumbers(array, MAX);

    for (i = 0; i < MAX; i++) {
        root = insertNode(root, array[i]);
    }

    printf("Sorted sequence:\n");
    printInOrder(root);

    return 0;
}