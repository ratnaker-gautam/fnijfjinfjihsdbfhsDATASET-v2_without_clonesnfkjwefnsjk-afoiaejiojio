//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    int frequency;
    struct Node *left, *right;
} Node;

Node* createNode(char character, int frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

typedef struct PriorityQueue {
    Node* nodes[MAX_TREE_NODES];
    int size;
} PriorityQueue;

void initQueue(PriorityQueue* queue) {
    queue->size = 0;
}

void enqueue(PriorityQueue* queue, Node* node) {
    queue->nodes[queue->size++] = node;
    // Sort the queue based on frequency
    for (int i = queue->size - 1; i > 0; --i) {
        if (queue->nodes[i]->frequency < queue->nodes[i - 1]->frequency) {
            Node* temp = queue->nodes[i];
            queue->nodes[i] = queue->nodes[i - 1];
            queue->nodes[i - 1] = temp;
        } else {
            break;
        }
    }
}

Node* dequeue(PriorityQueue* queue) {
    if (queue->size == 0) return NULL;
    Node* node = queue->nodes[0];
    for (int i = 1; i < queue->size; ++i) {
        queue->nodes[i - 1] = queue->nodes[i];
    }
    --queue->size;
    return node;
}

int isLeaf(Node* node) {
    return node->left == NULL && node->right == NULL;
}

void buildHuffmanTree(PriorityQueue* queue, Node** root) {
    while (queue->size > 1) {
        Node* left = dequeue(queue);
        Node* right = dequeue(queue);
        Node* combined = createNode('\0', left->frequency + right->frequency);
        combined->left = left;
        combined->right = right;
        enqueue(queue, combined);
    }
    *root = dequeue(queue);
}

void printCodes(Node* root, char* code, int depth) {
    if (root == NULL) return;
    if (isLeaf(root)) {
        code[depth] = '\0';
        printf("%c: %s\n", root->character, code);
        return;
    }
    code[depth] = '0';
    printCodes(root->left, code, depth + 1);
    code[depth] = '1';
    printCodes(root->right, code, depth + 1);
}

void calculateFrequency(const char* str, int* freq) {
    while (*str) {
        freq[(unsigned char)*str]++;
        str++;
    }
}

void freeTree(Node* node) {
    if (node == NULL) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main() {
    const char* input = "hello huffman coding";
    int freq[MAX_TREE_NODES] = {0};
    
    calculateFrequency(input, freq);
    
    PriorityQueue queue;
    initQueue(&queue);
    
    for (int i = 0; i < MAX_TREE_NODES; ++i) {
        if (freq[i]) {
            enqueue(&queue, createNode((char)i, freq[i]));
        }
    }

    Node* root = NULL;
    buildHuffmanTree(&queue, &root);
    
    char code[MAX_TREE_NODES];
    printf("Character Codes:\n");
    printCodes(root, code, 0);
    
    freeTree(root);
    return 0;
}