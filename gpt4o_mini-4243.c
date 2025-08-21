//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

// Node structure for Huffman Tree
struct Node {
    char character;
    int frequency;
    struct Node *left, *right;
};

// Priority queue for the Huffman algorithm
struct MinHeap {
    int size;
    struct Node *array[MAX_TREE_NODES];
};

struct Node* createNode(char character, int frequency) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->character = character;
    node->frequency = frequency;
    node->left = node->right = NULL;
    return node;
}

struct MinHeap* createMinHeap() {
    struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    minHeap->size = 0;
    return minHeap;
}

// Swap function for the priority queue
void swapNode(struct Node** a, struct Node** b) {
    struct Node* temp = *a;
    *a = *b;
    *b = temp;
}

// Functions to build the min heap
void minHeapify(struct MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->frequency < minHeap->array[smallest]->frequency) {
        smallest = left;
    }

    if (right < minHeap->size && minHeap->array[right]->frequency < minHeap->array[smallest]->frequency) {
        smallest = right;
    }

    if (smallest != idx) {
        swapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

struct Node* extractMin(struct MinHeap* minHeap) {
    if (minHeap->size == 0) 
        return NULL;

    struct Node* minNode = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    minHeap->size--;
    minHeapify(minHeap, 0);

    return minNode;
}

void insertMinHeap(struct MinHeap* minHeap, struct Node* node) {
    minHeap->array[minHeap->size] = node;
    int i = minHeap->size;
    minHeap->size++;

    while (i && minHeap->array[i]->frequency < minHeap->array[(i - 1) / 2]->frequency) {
        swapNode(&minHeap->array[i], &minHeap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void buildHuffmanTree(char characters[], int frequencies[], int size) {
    struct Node *left, *right, *top;
    struct MinHeap* minHeap = createMinHeap();

    for (int i = 0; i < size; i++) {
        insertMinHeap(minHeap, createNode(characters[i], frequencies[i]));
    }

    while (minHeap->size != 1) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);

        top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }

    printHuffmanCodes(minHeap->array[0], "", 0);
}

// Function to print the encoded characters
void printHuffmanCodes(struct Node* root, char* code, int idx) {
    if (root->left) {
        code[idx] = '0';
        printHuffmanCodes(root->left, code, idx + 1);
    }
    if (root->right) {
        code[idx] = '1';
        printHuffmanCodes(root->right, code, idx + 1);
    }
    if (!root->left && !root->right) {
        code[idx] = '\0';
        printf("%c: %s\n", root->character, code);
    }
}

// Driver code
int main() {
    char characters[] = { 'a', 'b', 'c', 'd', 'e', 'f' };
    int frequencies[] = { 5, 9, 12, 13, 16, 45 };
    int size = sizeof(characters) / sizeof(characters[0]);

    printf("Characters and their frequencies:\n");
    for (int i = 0; i < size; i++) {
        printf("%c: %d\n", characters[i], frequencies[i]);
    }

    printf("\nHuffman Codes:\n");
    buildHuffmanTree(characters, frequencies, size);

    return 0;
}