//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: single-threaded
// Huffman Coding Implementation

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256

// Structure to represent a node in the Huffman tree
typedef struct Node {
    int frequency;
    char data;
    struct Node* left;
    struct Node* right;
} Node;

// Function to create a new node
Node* newNode(int frequency, char data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->frequency = frequency;
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Function to find the node with the minimum frequency
Node* findMin(Node* root) {
    Node* min = root;
    while (min->left != NULL) {
        if (min->left->frequency < min->frequency) {
            min = min->left;
        } else if (min->right->frequency < min->frequency) {
            min = min->right;
        }
    }
    return min;
}

// Function to merge two nodes
Node* merge(Node* a, Node* b) {
    Node* parent = newNode(a->frequency + b->frequency, '\0');
    parent->left = a;
    parent->right = b;
    return parent;
}

// Function to build the Huffman tree
Node* buildTree(int freq[], int size) {
    Node* root = NULL;
    for (int i = 0; i < size; i++) {
        root = merge(root, newNode(freq[i], i));
    }
    return root;
}

// Function to traverse the Huffman tree and print the codes
void traverse(Node* root, int* code, int len) {
    if (root->left == NULL && root->right == NULL) {
        printf("%c: ", root->data);
        for (int i = 0; i < len; i++) {
            printf("%d", code[i]);
        }
        printf("\n");
    } else {
        code[len] = 0;
        traverse(root->left, code, len + 1);
        code[len] = 1;
        traverse(root->right, code, len + 1);
    }
}

// Function to encode a message using Huffman Coding
void huffmanEncode(char* msg, int msgSize, int freq[]) {
    Node* root = buildTree(freq, MAX_CHARS);
    int code[MAX_CHARS];
    traverse(root, code, 0);
    printf("Huffman Encoding: ");
    for (int i = 0; i < msgSize; i++) {
        int index = msg[i];
        for (int j = 0; j < MAX_CHARS; j++) {
            if (code[j] == 1) {
                index = index >> 1;
            } else {
                break;
            }
        }
        printf("%d", index);
    }
    printf("\n");
}

// Function to decode a message using Huffman Coding
void huffmanDecode(char* msg, int msgSize) {
    int code[MAX_CHARS];
    int index = 0;
    int decoded[MAX_CHARS];
    for (int i = 0; i < msgSize; i++) {
        int bit = msg[i] - '0';
        code[index] = bit;
        index++;
        if (index == MAX_CHARS) {
            for (int j = 0; j < MAX_CHARS; j++) {
                decoded[j] = code[j];
            }
            for (int j = 0; j < MAX_CHARS; j++) {
                int temp = decoded[j];
                decoded[j] = decoded[MAX_CHARS - j - 1];
                decoded[MAX_CHARS - j - 1] = temp;
            }
            for (int j = 0; j < MAX_CHARS; j++) {
                printf("%c", decoded[j]);
            }
            printf("\n");
            index = 0;
        }
    }
}

int main() {
    char msg[] = "hello world";
    int msgSize = strlen(msg);
    int freq[MAX_CHARS];
    for (int i = 0; i < MAX_CHARS; i++) {
        freq[i] = 0;
    }
    for (int i = 0; i < msgSize; i++) {
        freq[msg[i]]++;
    }
    huffmanEncode(msg, msgSize, freq);
    huffmanDecode(msg, msgSize);
    return 0;
}