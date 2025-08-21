//MISTRAL-7B DATASET v1.0 Category: Binary search trees ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef struct Node {
    char symbol;
    struct Node* left;
    struct Node* right;
} Node;

Node* newNode(char symbol) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->symbol = symbol;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insertNode(Node* root, char symbol) {
    if (root == NULL) {
        root = newNode(symbol);
    } else if (symbol < root->symbol) {
        root->left = insertNode(root->left, symbol);
    } else if (symbol > root->symbol) {
        root->right = insertNode(root->right, symbol);
    }
    return root;
}

void inOrderTraversal(Node* node, char* output) {
    if (node == NULL) {
        return;
    }

    inOrderTraversal(node->left, output);
    output[strlen(output)] = node->symbol;
    inOrderTraversal(node->right, output);
}

int main() {
    char* crypticOutput = (char*) malloc(100 * sizeof(char));
    Node* root = NULL;
    int i;

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        root = insertNode(root, rand() % 26 + 'A');
    }

    inOrderTraversal(root, crypticOutput);

    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    write(fd, crypticOutput, strlen(crypticOutput));
    close(fd);

    free(crypticOutput);
    freeTree(root);

    return 0;
}

void freeTree(Node* node) {
    if (node == NULL) {
        return;
    }

    freeTree(node->left);
    freeTree(node->right);
    free(node);
}