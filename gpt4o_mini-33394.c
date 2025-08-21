//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
} Node;

typedef struct {
    Node *nodes[MAX_TREE_NODES];
    int size;
} MinHeap;

// Function to create a new node
Node *createNode(char character, unsigned frequency) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to create a MinHeap
MinHeap *createMinHeap() {
    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    return minHeap;
}

// Function to swap two nodes in MinHeap
void swapNode(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

// Function to heapify
void minHeapify(MinHeap *minHeap, int idx) {
    int smallest = idx;
    int leftChild = 2 * idx + 1;
    int rightChild = 2 * idx + 2;

    if (leftChild < minHeap->size && 
        minHeap->nodes[leftChild]->frequency < minHeap->nodes[smallest]->frequency)
        smallest = leftChild;

    if (rightChild < minHeap->size && 
        minHeap->nodes[rightChild]->frequency < minHeap->nodes[smallest]->frequency)
        smallest = rightChild;

    if (smallest != idx) {
        swapNode(&minHeap->nodes[smallest], &minHeap->nodes[idx]);
        minHeapify(minHeap, smallest);
    }
}

// Function to extract minimum node from MinHeap
Node *extractMin(MinHeap *minHeap) {
    Node *temp = minHeap->nodes[0];
    minHeap->nodes[0] = minHeap->nodes[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

// Function to insert a node into MinHeap
void insertHeap(MinHeap *minHeap, Node *node) {
    int i = minHeap->size++;
    while (i && node->frequency < minHeap->nodes[(i - 1) / 2]->frequency) {
        minHeap->nodes[i] = minHeap->nodes[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->nodes[i] = node;
}

// Function to build Huffman Tree
Node *buildHuffmanTree(char data[], int freq[], int size) {
    MinHeap *minHeap = createMinHeap();

    for (int i = 0; i < size; ++i)
        insertHeap(minHeap, createNode(data[i], freq[i]));

    while (minHeap->size != 1) {
        Node *left = extractMin(minHeap);
        Node *right = extractMin(minHeap);
        Node *sumNode = createNode('\0', left->frequency + right->frequency);
        sumNode->left = left;
        sumNode->right = right;
        insertHeap(minHeap, sumNode);
    }
    return extractMin(minHeap);
}

// Function to print the Huffman codes
void printCodes(Node *root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }
    
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }

    if (!(root->left) && !(root->right)) {
        printf("%c: ", root->character);
        for (int i = 0; i < top; ++i)
            printf("%d", arr[i]);
        printf("\n");
    }
}

// Helper function to calculate frequency of characters
void calculateFrequency(char *input, char data[], int freq[], int *size) {
    int table[MAX_TREE_NODES] = {0};
    
    for (int i = 0; input[i]; ++i)
        table[(unsigned char)input[i]]++;

    for (int i = 0; i < MAX_TREE_NODES; ++i) {
        if (table[i]) {
            data[*size] = (char)i;
            freq[*size] = table[i];
            (*size)++;
        }
    }
}

// Function to decode the encoded string
void decodeHuffman(Node *root, char *huffmanCode) {
    Node *current = root;
    while (*huffmanCode) {
        if (*huffmanCode == '0')
            current = current->left;
        else
            current = current->right;

        if (!(current->left) && !(current->right)) {
            printf("%c", current->character);
            current = root;
        }
        huffmanCode++;
    }
}

int main() {
    char input[MAX_TREE_NODES];
    printf("Enter a string to encode: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    char data[MAX_TREE_NODES];
    int freq[MAX_TREE_NODES];
    int size = 0;

    calculateFrequency(input, data, freq, &size);

    Node *root = buildHuffmanTree(data, freq, size);

    int arr[MAX_TREE_NODES], top = 0;
    printf("Huffman Codes:\n");
    printCodes(root, arr, top);

    // Sample huffman code to decode (for illustration)
    // In practice, you would need to store generated codes during encoding
    char huffmanCode[] = "110010100"; // Example Huffman code
    printf("\nDecoded string: ");
    decodeHuffman(root, huffmanCode);
    printf("\n");

    return 0;
}