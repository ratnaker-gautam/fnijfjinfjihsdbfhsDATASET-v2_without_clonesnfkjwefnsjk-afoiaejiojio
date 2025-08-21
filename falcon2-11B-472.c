//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 256

typedef struct node {
    char c;
    int freq;
    struct node *left, *right;
} Node;

// Helper function to create a new node
Node* newNode(char c, int freq) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->c = c;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

// Function to count frequency of characters in a string
int countFreq(char *str) {
    int freq[MAX] = {0};
    int i = 0;
    while (str[i]!= '\0') {
        freq[str[i]]++;
        i++;
    }
    return i;
}

// Function to find the minimum frequency among all characters
int findMinFreq(int freq[], int n) {
    int min = freq[0];
    int minIndex = 0;
    for (int i = 1; i < n; i++) {
        if (freq[i] < min) {
            min = freq[i];
            minIndex = i;
        }
    }
    return minIndex;
}

// Function to construct the Huffman tree
void buildTree(Node** root, int freq[], int n) {
    if (n == 0) {
        return;
    }
    
    int minIndex = findMinFreq(freq, n);
    Node* node1 = newNode('1', freq[minIndex]);
    Node* node2 = newNode('0', freq[minIndex]);
    node1->left = node2;
    node2->right = node1;
    node1->freq = node2->freq = 0;
    node1->left = node2->left = NULL;
    node1->right = node2->right = NULL;
    buildTree(&node1->left, freq, n - 1);
    buildTree(&node1->right, freq, n - 1);
}

// Function to encode a character using Huffman coding
int encode(Node* root, char c) {
    if (root == NULL) {
        return -1;
    }
    if (root->c == c) {
        return root->freq;
    }
    int leftFreq = encode(root->left, c);
    int rightFreq = encode(root->right, c);
    if (leftFreq > rightFreq) {
        root->freq += leftFreq;
        root->left = NULL;
    } else {
        root->freq += rightFreq;
        root->right = NULL;
    }
    return root->freq;
}

// Function to decode a character using Huffman coding
char decode(Node* root, int code) {
    if (root == NULL) {
        return -1;
    }
    if (root->freq == code) {
        return root->c;
    }
    int leftCode = decode(root->left, code - root->freq);
    int rightCode = decode(root->right, code - root->freq);
    if (leftCode > rightCode) {
        return root->c;
    } else {
        return decode(root->right, code - root->freq);
    }
}

// Main function
int main() {
    char str[] = "AABBBCCC";
    int freq[256] = {0};
    int n = countFreq(str);
    Node** root = (Node**)malloc(n * sizeof(Node*));
    buildTree(root, freq, n);
    char encodedStr[256] = {0};
    for (int i = 0; i < n; i++) {
        int code = encode(root[i], str[i]);
        if (code == -1) {
            encodedStr[i] = '?';
        } else {
            encodedStr[i] = decode(root[i], code);
        }
    }
    printf("Encoded string: %s\n", encodedStr);
    return 0;
}