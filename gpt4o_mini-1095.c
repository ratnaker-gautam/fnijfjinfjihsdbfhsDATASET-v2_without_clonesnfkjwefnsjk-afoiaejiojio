//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

// A node in the Huffman tree
struct HuffmanNode {
    char character;
    unsigned frequency;
    struct HuffmanNode *left, *right;
};

// A priority queue structure
struct PriorityQueue {
    int size;
    struct HuffmanNode **array;
};

// Creating a new Huffman node
struct HuffmanNode *createNode(char character, unsigned frequency) {
    struct HuffmanNode *newNode = (struct HuffmanNode *)malloc(sizeof(struct HuffmanNode));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Creating the priority queue
struct PriorityQueue *createPriorityQueue(int capacity) {
    struct PriorityQueue *pq = (struct PriorityQueue *)malloc(sizeof(struct PriorityQueue));
    pq->size = 0;
    pq->array = (struct HuffmanNode **)malloc(capacity * sizeof(struct HuffmanNode *));
    return pq;
}

// Swapping two nodes for the priority queue
void swapNode(struct HuffmanNode **a, struct HuffmanNode **b) {
    struct HuffmanNode *temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify function to maintain the min-heap property of the priority queue
void minHeapify(struct PriorityQueue *pq, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < pq->size && pq->array[left]->frequency < pq->array[smallest]->frequency) {
        smallest = left;
    }
    if (right < pq->size && pq->array[right]->frequency < pq->array[smallest]->frequency) {
        smallest = right;
    }
    if (smallest != idx) {
        swapNode(&pq->array[smallest], &pq->array[idx]);
        minHeapify(pq, smallest);
    }
}

// Inserting a new node into the priority queue
void insertPriorityQueue(struct PriorityQueue *pq, struct HuffmanNode *newNode) {
    pq->array[pq->size] = newNode;
    int i = pq->size++;
    while (i && pq->array[i]->frequency < pq->array[(i - 1) / 2]->frequency) {
        swapNode(&pq->array[i], &pq->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Removing the node with the smallest frequency from the priority queue
struct HuffmanNode *removeMin(struct PriorityQueue *pq) {
    if (pq->size == 0)
        return NULL;

    struct HuffmanNode *temp = pq->array[0];
    pq->array[0] = pq->array[--pq->size];
    minHeapify(pq, 0);
    return temp;
}

// Building the Huffman tree
struct HuffmanNode *buildHuffmanTree(char characters[], unsigned frequencies[], int size) {
    struct PriorityQueue *pq = createPriorityQueue(size);
    
    for (int i = 0; i < size; ++i) {
        insertPriorityQueue(pq, createNode(characters[i], frequencies[i]));
    }

    while (pq->size != 1) {
        struct HuffmanNode *left = removeMin(pq);
        struct HuffmanNode *right = removeMin(pq);
        struct HuffmanNode *parent = createNode('$', left->frequency + right->frequency);
        parent->left = left;
        parent->right = right;
        insertPriorityQueue(pq, parent);
    }

    return removeMin(pq);
}

// Function to store the Huffman codes in an array
void storeCodes(struct HuffmanNode *root, int arr[], int top, char codes[][MAX_TREE_NODES]) {
    if (root->left) {
        arr[top] = 0;
        storeCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        storeCodes(root->right, arr, top + 1, codes);
    }
    if (!(root->left) && !(root->right)) {
        codes[(unsigned char)root->character][0] = '\0';
        for (int i = 0; i < top; ++i) {
            sprintf(codes[(unsigned char)root->character] + strlen(codes[(unsigned char)root->character]), "%d", arr[i]);
        }
    }
}

// Function to print the codes
void printHuffmanCodes(char codes[][MAX_TREE_NODES]) {
    printf("Huffman Codes:\n");
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (codes[i][0] != '\0') {
            printf("Character: %c | Code: %s\n", (char)i, codes[i]);
        }
    }
}

int main() {
    char text[] = "Elementary, my dear Watson! The game is afoot!";
    int frequency[MAX_TREE_NODES] = {0};

    // Calculating frequencies of each character
    for (int i = 0; text[i] != '\0'; i++) {
        frequency[(unsigned char)text[i]]++;
    }

    char characters[MAX_TREE_NODES];
    unsigned freq[MAX_TREE_NODES];
    int size = 0;

    // Collecting unique characters and their frequencies
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (frequency[i] > 0) {
            characters[size] = i;
            freq[size] = frequency[i];
            size++;
        }
    }

    struct HuffmanNode *root = buildHuffmanTree(characters, freq, size);
    char codes[MAX_TREE_NODES][MAX_TREE_NODES] = {0};
    int arr[MAX_TREE_NODES], top = 0;

    // Generating codes
    storeCodes(root, arr, top, codes);
    printHuffmanCodes(codes);

    return 0;
}