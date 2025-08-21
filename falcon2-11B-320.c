//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a binary tree node
struct node {
    int frequency;
    int bit;
    struct node *left;
    struct node *right;
};

// Function to create a binary tree node
struct node *createNode(int freq) {
    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    newNode->frequency = freq;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to build a binary tree from an array of frequencies
struct node* buildTree(int frequencies[], int n) {
    struct node *root = NULL;
    int i, j;

    for (i = 0; i < n; i++) {
        struct node *temp = createNode(frequencies[i]);
        if (root == NULL) {
            root = temp;
        } else {
            struct node *ptr = root;
            while (ptr!= NULL) {
                if (temp->frequency < ptr->frequency) {
                    if (ptr->left == NULL) {
                        ptr->left = temp;
                        break;
                    } else {
                        ptr = ptr->left;
                    }
                } else {
                    if (ptr->right == NULL) {
                        ptr->right = temp;
                        break;
                    } else {
                        ptr = ptr->right;
                    }
                }
            }
        }
    }

    return root;
}

// Function to print the binary tree
void printTree(struct node* node, int indent) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < indent; i++) {
        printf("  ");
    }

    printf("%c %d\n", node->bit? '1' : '0', node->frequency);

    if (node->left!= NULL) {
        printTree(node->left, indent + 1);
    }

    if (node->right!= NULL) {
        printTree(node->right, indent + 1);
    }
}

// Function to calculate the Huffman code for a given frequency
void calculateHuffmanCode(int frequencies[], int n, int *huffmanCode) {
    struct node *root = buildTree(frequencies, n);

    struct node *ptr = root;
    while (ptr!= NULL) {
        if (ptr->frequency == 1) {
            huffmanCode[ptr->bit] = 1;
        } else {
            huffmanCode[ptr->bit] = 0;
        }

        ptr = ptr->left;
    }
}

// Function to compress a given string using Huffman coding
void compress(char *input, int *huffmanCode, int n) {
    int i, j;
    char *output = (char*)malloc(n * sizeof(char));

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (input[j] == huffmanCode[i]) {
                output[i] = input[j];
                break;
            }
        }
    }

    strcpy(input, output);
}

// Function to decompress a given string using Huffman coding
void decompress(char *input, int *huffmanCode, int n) {
    int i, j;
    char *output = (char*)malloc(n * sizeof(char));

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (input[j] == huffmanCode[i]) {
                output[i] = input[j];
                break;
            }
        }
    }

    strcpy(input, output);
}

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog";
    int frequencies[256] = {0};

    int n = strlen(input);
    for (int i = 0; i < n; i++) {
        frequencies[input[i]]++;
    }

    int huffmanCode[256] = {0};
    calculateHuffmanCode(frequencies, n, huffmanCode);

    compress(input, huffmanCode, n);
    printf("Compressed string: %s\n", input);

    decompress(input, huffmanCode, n);
    printf("Decompressed string: %s\n", input);

    return 0;
}