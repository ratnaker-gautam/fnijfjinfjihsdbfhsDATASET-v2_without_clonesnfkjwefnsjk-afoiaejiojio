//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Alan Turing
// Huffman Coding Implementation in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a character and its frequency
struct CharFreq {
    char c;
    int freq;
};

// Structure to store a node in the Huffman tree
struct Node {
    struct CharFreq data;
    struct Node *left, *right;
};

// Function to create a new node
struct Node* newNode(char c, int freq) {
    struct Node* node = (struct Node*) malloc(sizeof(struct Node));
    node->data.c = c;
    node->data.freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to find the minimum frequency node in the given array
struct Node* findMinFreqNode(struct Node* arr[], int n) {
    struct Node* minNode = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i]->data.freq < minNode->data.freq) {
            minNode = arr[i];
        }
    }
    return minNode;
}

// Function to insert a new node into the Huffman tree
void insertNode(struct Node** root, struct Node* node) {
    if (*root == NULL) {
        *root = node;
    } else {
        struct Node* current = *root;
        while (current->left != NULL && current->right != NULL) {
            if (current->data.freq > node->data.freq) {
                if (current->left->data.freq > current->right->data.freq) {
                    current = current->left;
                } else {
                    current = current->right;
                }
            } else {
                if (current->left->data.freq > node->data.freq) {
                    current = current->left;
                } else {
                    current = current->right;
                }
            }
        }
        if (current->left == NULL) {
            current->left = node;
        } else {
            current->right = node;
        }
    }
}

// Function to build the Huffman tree
struct Node* buildHuffmanTree(struct Node* arr[], int n) {
    struct Node* root = NULL;
    for (int i = 0; i < n - 1; i++) {
        struct Node* node = findMinFreqNode(arr, n);
        insertNode(&root, node);
    }
    return root;
}

// Function to encode the given data
void encode(struct Node* root, char* data) {
    struct Node* current = root;
    int i = 0;
    while (i < strlen(data)) {
        if (current->data.c == data[i]) {
            current = current->left;
        } else {
            current = current->right;
        }
        i++;
    }
    printf("%d", current->data.freq);
}

// Function to decode the encoded data
void decode(struct Node* root, char* data) {
    struct Node* current = root;
    int i = 0;
    while (i < strlen(data)) {
        if (current->data.freq < data[i]) {
            current = current->left;
        } else {
            current = current->right;
        }
        i++;
    }
    printf("%c", current->data.c);
}

int main() {
    char data[] = "aabcccccaaa";
    struct Node* arr[strlen(data)];
    for (int i = 0; i < strlen(data); i++) {
        arr[i] = newNode(data[i], 1);
    }
    struct Node* root = buildHuffmanTree(arr, strlen(data));
    encode(root, data);
    decode(root, "110101010101111");
    return 0;
}