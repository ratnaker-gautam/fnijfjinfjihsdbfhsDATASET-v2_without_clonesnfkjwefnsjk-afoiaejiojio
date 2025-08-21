//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// structure for a node in the tree
typedef struct node {
    char data;
    int count;
    struct node *left;
    struct node *right;
} Node;

// function to create a new node
Node* createNode(char data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory error\n");
        exit(0);
    }
    newNode->data = data;
    newNode->count = 0;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// function to insert a string into the tree
void insert(Node* root, char* str) {
    int len = strlen(str);
    if (len == 0) {
        return;
    }
    Node* current = root;
    for (int i = 0; i < len; i++) {
        char ch = str[i];
        if (current->left == NULL) {
            current->left = createNode(ch);
        } else if (current->right == NULL) {
            current->right = createNode(ch);
        } else if (current->left->data == ch) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    current->count++;
}

// function to search for a string in the tree
int search(Node* root, char* str) {
    int len = strlen(str);
    if (len == 0) {
        return 0;
    }
    Node* current = root;
    for (int i = 0; i < len; i++) {
        char ch = str[i];
        if (current->left == NULL || current->left->data!= ch) {
            current = current->right;
        } else {
            current = current->left;
        }
        if (current == NULL) {
            return 0;
        }
    }
    return current->count;
}

// function to print all strings in the tree
void printTree(Node* root) {
    if (root == NULL) {
        return;
    }
    printf("%c (%d)\n", root->data, root->count);
    printTree(root->left);
    printTree(root->right);
}

int main() {
    Node* root = createNode(' ');
    insert(root, "hello");
    insert(root, "world");
    insert(root, "test");
    insert(root, "example");
    insert(root, "test2");
    printTree(root);
    printf("Searching for 'test': %d\n", search(root, "test"));
    printf("Searching for 'example': %d\n", search(root, "example"));
    printf("Searching for 'test2': %d\n", search(root, "test2"));
    printf("Searching for 'unknown': %d\n", search(root, "unknown"));
    return 0;
}