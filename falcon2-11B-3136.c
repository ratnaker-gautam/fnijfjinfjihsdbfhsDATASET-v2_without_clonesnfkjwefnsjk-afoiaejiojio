//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

typedef struct Node {
    char ch;
    int frequency;
    struct Node *left;
    struct Node *right;
} Node;

Node* createNode(char ch, int frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->ch = ch;
    newNode->frequency = frequency;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, char ch, int frequency) {
    if (root == NULL) {
        root = createNode(ch, frequency);
        return root;
    }
    if (ch < root->ch)
        root->left = insert(root->left, ch, frequency);
    else
        root->right = insert(root->right, ch, frequency);
    return root;
}

Node* build_tree(Node **root, int *counts, int n) {
    int i;
    for (i = 0; i < n; i++) {
        Node *newNode = createNode(counts[i], i);
        insert(root, counts[i], i);
    }
    return root;
}

void inorder(Node* root) {
    if (root!= NULL) {
        inorder(root->left);
        printf("%c %d\n", root->ch, root->frequency);
        inorder(root->right);
    }
}

void build_code_tree(Node *root, Node **code_tree, int *code_counts, int n) {
    int i;
    for (i = 0; i < n; i++) {
        Node *newNode = createNode(code_counts[i], i);
        insert(code_tree, code_counts[i], i);
    }
    return root;
}

void build_code(Node *root, Node *code_tree, int *code_counts, int n, char *str) {
    int i;
    for (i = 0; i < n; i++) {
        if (root->frequency == code_counts[i]) {
            printf("%c", str[i]);
            if (root->left!= NULL)
                build_code(root->left, code_tree, code_counts, n, str);
            if (root->right!= NULL)
                build_code(root->right, code_tree, code_counts, n, str);
            return;
        }
    }
}

int main() {
    int n;
    printf("Enter the number of characters: ");
    scanf("%d", &n);
    char str[n];
    printf("Enter the string: ");
    scanf("%s", str);
    int counts[n];
    int i;
    for (i = 0; i < n; i++)
        counts[i] = 0;
    for (i = 0; i < n; i++)
        counts[str[i]]++;
    Node *root = build_tree(&root, counts, n);
    inorder(root);
    Node *code_tree = createNode('\0', 0);
    int code_counts[256];
    for (i = 0; i < 256; i++)
        code_counts[i] = 0;
    build_code_tree(root, &code_tree, code_counts, 256);
    printf("\nCode Tree:\n");
    inorder(code_tree);
    char code[256];
    build_code(root, code_tree, code_counts, 256, str);
    printf("\nCompressed String: %s\n", code);
    return 0;
}