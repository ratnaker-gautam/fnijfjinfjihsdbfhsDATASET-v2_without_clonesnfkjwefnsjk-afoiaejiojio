//MISTRAL-7B DATASET v1.0 Category: Binary search trees ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_CHAR 256
typedef struct Node {
    char data[MAX_CHAR];
    struct Node* left;
    struct Node* right;
} Node;
Node* createNode(char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
Node* insertNode(Node* root, Node* newNode) {
    if (root == NULL) {
        return newNode;
    }
    if (strcmp(newNode->data, root->data) < 0) {
        root->left = insertNode(root->left, newNode);
    } else {
        root->right = insertNode(root->right, newNode);
    }
    return root;
}
void traverseInOrder(Node* root) {
    if (root != NULL) {
        traverseInOrder(root->left);
        printf("%s\n", root->data);
        traverseInOrder(root->right);
    }
}
void generateRandomString(char* str, int length) {
    int i;
    for (i = 0; i < length; i++) {
        str[i] = 'A' + rand() % 26;
    }
    str[length] = '\0';
}
int main() {
    srand(time(NULL));
    int numNodes = 16;
    Node* root = NULL;
    int i;
    for (i = 0; i < numNodes; i++) {
        char str[MAX_CHAR];
        generateRandomString(str, rand() % 10 + 5);
        Node* newNode = createNode(str);
        root = insertNode(root, newNode);
    }
    printf("The binary search tree in puzzling style:\n");
    traverseInOrder(root);
    free(root);
    return 0;
}