//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct node {
    char ch;
    int freq;
    struct node *left, *right;
} node;

node *createNode(char ch, int freq) {
    node *n = (node *)malloc(sizeof(node));
    n->ch = ch;
    n->freq = freq;
    n->left = n->right = NULL;
    return n;
}

int compare(const void *a, const void *b) {
    return ((node *)a)->freq - ((node *)b)->freq;
}

node *buildTree(int *freq) {
    int n = 0;
    for (int i = 0; i < MAX_CHAR; i++)
        n += freq[i];
    if (n == 0)
        return NULL;

    node *nodes[n];
    int j = 0;
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i] > 0)
            nodes[j++] = createNode(i, freq[i]);
    }

    qsort(nodes, j, sizeof(node *), compare);

    while (j > 1) {
        node *left = nodes[0];
        node *right = nodes[1];
        node *parent = createNode('$', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        nodes[0] = parent;
        qsort(nodes, j--, sizeof(node *), compare);
    }

    return nodes[0];
}

void encode(node *root, char *code, int index, char *encoded) {
    if (root == NULL)
        return;
    if (root->ch != '$') {
        encoded[index] = code[index];
        encoded[index + 1] = '\0';
        printf("%c: %s\n", root->ch, encoded);
        return;
    }

    code[index] = '0';
    encode(root->left, code, index + 1, encoded);
    code[index] = '1';
    encode(root->right, code, index + 1, encoded);
}

void printCodes(node *root, char *code, int index) {
    if (root == NULL)
        return;
    if (root->ch != '$') {
        code[index] = '\0';
        printf("%c: %s\n", root->ch, code);
        return;
    }

    code[index] = '0';
    printCodes(root->left, code, index + 1);
    code[index] = '1';
    printCodes(root->right, code, index + 1);
}

void decode(node *root, char *encoded, int index) {
    if (root == NULL)
        return;
    if (root->ch != '$') {
        printf("%c", root->ch);
        return;
    }

    if (encoded[index] == '0')
        decode(root->left, encoded, index + 1);
    else
        decode(root->right, encoded, index + 1);
}

int main() {
    char input[] = "Huffman Coding";
    int freq[MAX_CHAR] = {0};

    for (int i = 0; input[i]; i++)
        freq[input[i]]++;

    node *root = buildTree(freq);

    char code[MAX_CHAR];
    char encoded[MAX_CHAR] = "";

    encode(root, code, 0, encoded);

    printf("\nEncoded String: %s\n", encoded);

    char decoded[MAX_CHAR] = "";

    decode(root, encoded, 0);

    printf("\nDecoded String: %s\n", decoded);

    printCodes(root, code, 0);

    return 0;
}