//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_COMPRESSED_SIZE 2048

// Node structure for Huffman Tree
typedef struct Node {
    char character;
    int frequency;
    struct Node *left, *right;
} Node;

// Min-Heap for Huffman Tree
typedef struct MinHeap {
    int size;
    int capacity;
    Node **array;
} MinHeap;

// Function to create a new Node
Node* createNode(char character, int frequency) {
    Node* newNode = (Node *)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to create a Min-Heap
MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (Node **)malloc(minHeap->capacity * sizeof(Node *));
    return minHeap;
}

// Function to swap two nodes
void swapNode(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

// Function to min-heapify
void minHeapify(MinHeap *minHeap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < minHeap->size && minHeap->array[left]->frequency < minHeap->array[smallest]->frequency)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->frequency < minHeap->array[smallest]->frequency)
        smallest = right;

    if (smallest != index) {
        swapNode(&(minHeap->array[smallest]), &(minHeap->array[index]));
        minHeapify(minHeap, smallest);
    }
}

// Function to check if size is one
int isSizeOne(MinHeap *minHeap) {
    return (minHeap->size == 1);
}

// Function to extract minimum value node
Node* extractMin(MinHeap *minHeap) {
    Node *temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    minHeap->size--;
    minHeapify(minHeap, 0);
    return temp;
}

// Function to insert a new node
void insertMinHeap(MinHeap *minHeap, Node *node) {
    minHeap->size++;
    int i = minHeap->size - 1;

    while (i && node->frequency < minHeap->array[(i - 1) / 2]->frequency) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;
}

// Function to build the Min-Heap
void buildMinHeap(MinHeap *minHeap) {
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; i--)
        minHeapify(minHeap, i);
}

// Function to build the Huffman Tree
Node* buildHuffmanTree(char characters[], int frequency[], int size) {
    Node *left, *right, *top;
    MinHeap *minHeap = createMinHeap(size);

    for (int i = 0; i < size; i++)
        insertMinHeap(minHeap, createNode(characters[i], frequency[i]));

    buildMinHeap(minHeap);

    while (!isSizeOne(minHeap)) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);

        top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;

        insertMinHeap(minHeap, top);
    }

    return extractMin(minHeap);
}

// Function to generate Huffman codes
void generateHuffmanCodes(Node *root, int arr[], int top, char huffmanCodes[][MAX_INPUT_SIZE]) {
    if (root->left) {
        arr[top] = 0;
        generateHuffmanCodes(root->left, arr, top + 1, huffmanCodes);
    }

    if (root->right) {
        arr[top] = 1;
        generateHuffmanCodes(root->right, arr, top + 1, huffmanCodes);
    }

    if (!root->left && !root->right) {
        huffmanCodes[(int)root->character][0] = '\0';
        for (int i = 0; i < top; i++) {
            huffmanCodes[(int)root->character][i] = arr[i] + '0';
        }
        huffmanCodes[(int)root->character][top] = '\0';
    }
}

// Main compression function
void compress(const char *input, char *output) {
    int frequency[256] = {0};
    char huffmanCodes[256][MAX_INPUT_SIZE];
    
    for (int i = 0; input[i]; i++) {
        frequency[(unsigned char)input[i]]++;
    }

    // Create the Huffman Tree
    char characters[256];
    int freqCount = 0;
    for (int i = 0; i < 256; i++) {
        if (frequency[i]) {
            characters[freqCount] = (char)i;
            frequency[freqCount] = frequency[i];
            freqCount++;
        }
    }

    Node *root = buildHuffmanTree(characters, frequency, freqCount);

    int arr[MAX_INPUT_SIZE], top = 0;
    memset(huffmanCodes, 0, sizeof(huffmanCodes));

    generateHuffmanCodes(root, arr, top, huffmanCodes);

    // Create compressed output
    output[0] = '\0';
    for (int i = 0; input[i]; i++) {
        strcat(output, huffmanCodes[(unsigned char)input[i]]);
        strcat(output, " ");
    }
}

// Testing and Execution Function
int main() {
    char input[MAX_INPUT_SIZE], output[MAX_COMPRESSED_SIZE];

    printf("Enter a string to compress: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    compress(input, output);
    printf("Compressed Output: %s\n", output);

    return 0;
}