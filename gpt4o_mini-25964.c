//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    int frequency;
    struct Node *left, *right;
} Node;

Node *createNode(char character, int frequency) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

int comparator(const void *p, const void *q) {
    return ((Node *)p)->frequency - ((Node *)q)->frequency;
}

Node *buildHuffmanTree(char *data, int *freq, int size) {
    Node *nodes[MAX_TREE_NODES];
    for (int i = 0; i < size; i++) {
        nodes[i] = createNode(data[i], freq[i]);
    }
    qsort(nodes, size, sizeof(Node *), comparator);
    while (size > 1) {
        Node *left = nodes[0];
        Node *right = nodes[1];
        Node *top = createNode('\0', left->frequency + right->frequency);
        top->left = left;
        top->right = right;
        nodes[1] = top;
        memmove(nodes, nodes + 1, (size - 1) * sizeof(Node *));
        size--;
        nodes[size - 1] = top;  // Add new node
        qsort(nodes, size, sizeof(Node *), comparator);
    }
    return nodes[0];
}

void generateCodes(Node *root, char *code, int depth, char codes[MAX_TREE_NODES][MAX_TREE_NODES]) {
    if (root->left) {
        code[depth] = '0';
        generateCodes(root->left, code, depth + 1, codes);
    }
    if (root->right) {
        code[depth] = '1';
        generateCodes(root->right, code, depth + 1, codes);
    }
    
    if (!root->left && !root->right) {
        code[depth] = '\0';
        strcpy(codes[(unsigned char)root->character], code);
    }
}

void encode(char *input, char codes[MAX_TREE_NODES][MAX_TREE_NODES]) {
    for (int i = 0; i < strlen(input); i++) {
        printf("%s", codes[(unsigned char)input[i]]);
    }
    printf("\n");
}

void decode(Node *root, char *encoded) {
    Node *current = root;
    for (int i = 0; encoded[i]; i++) {
        current = (encoded[i] == '0') ? current->left : current->right;
        if (!current->left && !current->right) {
            printf("%c", current->character);
            current = root;
        }
    }
    printf("\n");
}

void freeTree(Node *root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    char input[] = "huffman coding example";
    int freq[MAX_TREE_NODES] = {0};
    char codes[MAX_TREE_NODES][MAX_TREE_NODES] = {0};
    char *uniqueCharacters = NULL;
    
    // Count frequencies
    for (int i = 0; input[i]; i++) {
        freq[(unsigned char)input[i]]++;
    }

    // Get unique characters
    int size = 0;
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (freq[i] > 0) {
            size++;
        }
    }

    uniqueCharacters = (char *)malloc(size);
    int index = 0;
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (freq[i] > 0) {
            uniqueCharacters[index++] = (char)i;
        }
    }

    Node *root = buildHuffmanTree(uniqueCharacters, freq, size);
    char code[MAX_TREE_NODES];
    generateCodes(root, code, 0, codes);

    printf("Encoded Output: ");
    encode(input, codes);

    printf("Decoded Output: ");
    decode(root, "110000111110111101100"); // Example encoded message

    free(uniqueCharacters);
    freeTree(root);
    return 0;
}