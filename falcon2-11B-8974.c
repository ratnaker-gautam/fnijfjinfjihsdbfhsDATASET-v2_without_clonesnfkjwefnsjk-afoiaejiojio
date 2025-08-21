//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 100000
#define MIN_WEIGHT 1

struct Node {
    char data;
    int freq;
    struct Node *left;
    struct Node *right;
};

struct Node *createNode(char data, int freq) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->freq = freq;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node *insert(struct Node *root, char data, int freq) {
    if (root == NULL) {
        root = createNode(data, freq);
        return root;
    }
    if (data < root->data) {
        root->left = insert(root->left, data, freq);
    } else {
        root->right = insert(root->right, data, freq);
    }
    root->freq = root->left->freq + root->right->freq;
    return root;
}

void printTree(struct Node *root) {
    if (root!= NULL) {
        printTree(root->left);
        printf("%c %d\n", root->data, root->freq);
        printTree(root->right);
    }
}

int huffmanCode(struct Node *root, char *output) {
    int size = 0;
    while (root!= NULL) {
        size++;
        root = root->left;
    }
    size++;
    output[0] = 0;
    output[1] = 1;
    int index = 2;
    struct Node *curr = root;
    while (curr!= NULL) {
        output[index] = curr->data;
        index++;
        curr = curr->right;
    }
    return size;
}

int main() {
    char chars[MAX_FILE_SIZE];
    int freqs[MAX_FILE_SIZE];
    int freqCount = 0;
    int i = 0;
    char *input = NULL;

    while (fgets(chars, MAX_FILE_SIZE, stdin)!= NULL) {
        input = chars;
        int freq = 1;
        for (i = 0; chars[i]!= '\0'; i++) {
            freqs[i] = freq;
            freq++;
        }
    }

    struct Node *root = NULL;
    for (i = 0; i < MAX_FILE_SIZE; i++) {
        root = insert(root, input[i], freqs[i]);
    }

    char output[MAX_FILE_SIZE];
    int size = huffmanCode(root, output);

    printf("Huffman Coding: %s\n", output);

    return 0;
}