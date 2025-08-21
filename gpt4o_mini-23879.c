//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_CODE_LENGTH 256

// A node of the Huffman tree
struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
};

// A priority queue for the nodes
struct PriorityQueue {
    struct Node **array;
    int size;
};

// Creating a new node
struct Node* newNode(char character, unsigned frequency) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->character = character;
    temp->frequency = frequency;
    temp->left = temp->right = NULL;
    return temp;
}

// Function to create a priority queue
struct PriorityQueue* createPriorityQueue(int capacity) {
    struct PriorityQueue* pq = (struct PriorityQueue*)malloc(sizeof(struct PriorityQueue));
    pq->array = (struct Node**)malloc(capacity * sizeof(struct Node*));
    pq->size = 0;
    return pq;
}

// Swapping two nodes in the priority queue
void swapNodes(struct Node** a, struct Node** b) {
    struct Node* temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify function to maintain the min-heap property
void minHeapify(struct PriorityQueue* pq, int idx) {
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
        swapNodes(&pq->array[smallest], &pq->array[idx]);
        minHeapify(pq, smallest);
    }
}

// Function to extract the minimum node
struct Node* extractMin(struct PriorityQueue* pq) {
    struct Node* temp = pq->array[0];
    pq->array[0] = pq->array[pq->size - 1];
    pq->size--;
    minHeapify(pq, 0);
    return temp;
}

// Function to insert a new node
void insertPriorityQueue(struct PriorityQueue* pq, struct Node* node) {
    pq->array[pq->size] = node;
    pq->size++;
    int i = pq->size - 1;
    while (i && pq->array[i]->frequency < pq->array[(i - 1) / 2]->frequency) {
        swapNodes(&pq->array[i], &pq->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Building the Huffman tree
struct Node* buildHuffmanTree(char characters[], int frequencies[], int size) {
    struct PriorityQueue* pq = createPriorityQueue(size);
    
    for (int i = 0; i < size; i++) {
        insertPriorityQueue(pq, newNode(characters[i], frequencies[i]));
    }

    while (pq->size > 1) {
        struct Node* left = extractMin(pq);
        struct Node* right = extractMin(pq);
        struct Node* combined = newNode('\0', left->frequency + right->frequency);
        combined->left = left;
        combined->right = right;
        insertPriorityQueue(pq, combined);
    }

    return extractMin(pq);
}

// Function to print the Huffman codes
void printHuffmanCodes(struct Node* root, char* arr, int top) {
    if (root->left) {
        arr[top] = '0';
        printHuffmanCodes(root->left, arr, top + 1);
    }

    if (root->right) {
        arr[top] = '1';
        printHuffmanCodes(root->right, arr, top + 1);
    }

    if (!(root->left) && !(root->right)) {
        printf("Character: '%c' | Frequency: %d | Code: ", root->character, root->frequency);
        for (int i = 0; i < top; i++) {
            putchar(arr[i]);
        }
        putchar('\n');
    }
}

// Function to calculate frequencies of characters
void calculateFrequencies(const char* str, char characters[], int frequencies[], int* size) {
    int count[256] = {0};
    for (const char* temp = str; *temp; temp++) {
        count[(unsigned char)*temp]++;
    }

    for (int i = 0; i < 256; i++) {
        if (count[i]) {
            characters[*size] = (char)i;
            frequencies[*size] = count[i];
            (*size)++;
        }
    }
}

int main() {
    const char* inputString = "Huffman coding is amazing!";
    char characters[MAX_TREE_NODES];
    int frequencies[MAX_TREE_NODES];
    int size = 0;

    printf("🌟 Welcome to the Huffman Coding Program! 🌟\n");
    printf("Input String: \"%s\"\n\n", inputString);

    calculateFrequencies(inputString, characters, frequencies, &size);
    struct Node* root = buildHuffmanTree(characters, frequencies, size);

    char arr[MAX_CODE_LENGTH];
    printf("✨ Huffman Codes for Characters: ✨\n");
    printHuffmanCodes(root, arr, 0);

    return 0;
}