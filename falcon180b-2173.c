//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char ch;
    int freq;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(char ch, int freq) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory error\n");
        exit(0);
    }
    newNode->ch = ch;
    newNode->freq = freq;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, char ch) {
    if (root == NULL)
        return createNode(ch, 1);
    if (root->ch == ch)
        root->freq++;
    else if (ch < root->ch)
        root->left = insert(root->left, ch);
    else
        root->right = insert(root->right, ch);
    return root;
}

Node* buildTree(char text[], int n) {
    Node* root = NULL;
    for (int i = 0; i < n; i++) {
        if (isalpha(text[i])) {
            root = insert(root, tolower(text[i]));
        }
    }
    return root;
}

void encode(Node* root, char text[], int n, FILE* output) {
    if (root == NULL || root->left == NULL) {
        fprintf(output, "%c ", root->ch);
        return;
    }
    fprintf(output, "(%c", root->ch);
    encode(root->left, text, n, output);
    encode(root->right, text, n, output);
    fprintf(output, ")");
}

void decode(Node* root, char text[], int n, FILE* input) {
    char ch;
    while (fscanf(input, "%c", &ch)!= EOF) {
        if (isalpha(ch)) {
            printf("%c", ch);
        }
        else if (ch == '(') {
            decode(root->left, text, n, input);
        }
        else if (ch == ')') {
            decode(root->right, text, n, input);
        }
    }
}

int main() {
    char text[] = "Huffman coding is a lossless data compression algorithm.";
    int n = strlen(text);
    Node* root = buildTree(text, n);
    encode(root, text, n, stdout);
    printf("\n");
    FILE* input = fopen("compressed.txt", "wb");
    encode(root, text, n, input);
    fclose(input);
    input = fopen("compressed.txt", "rb");
    printf("Decompressed text:\n");
    decode(root, text, n, input);
    fclose(input);
    return 0;
}