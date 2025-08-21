//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    int frequency;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct Heap {
    int size;
    Node* array[MAX_TREE_NODES];
} Heap;

typedef struct Code {
    char character;
    char code[256];
} Code;

// Function to create a new tree node
Node* createNode(char character, int frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to create a heap
Heap* createHeap() {
    Heap* heap = (Heap*)malloc(sizeof(Heap));
    heap->size = 0;
    return heap;
}

// Function to swap two nodes in a heap
void swap(Node** a, Node** b) {
    Node* temp = *a;
    *a = *b;
    *b = temp;
}

// Function to heapify
void heapify(Heap* heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->array[left]->frequency < heap->array[smallest]->frequency)
        smallest = left;

    if (right < heap->size && heap->array[right]->frequency < heap->array[smallest]->frequency)
        smallest = right;

    if (smallest != index) {
        swap(&heap->array[smallest], &heap->array[index]);
        heapify(heap, smallest);
    }
}

// Function to insert a node into the heap
void insertHeap(Heap* heap, Node* node) {
    heap->array[heap->size] = node;
    int index = heap->size;
    heap->size++;

    while (index && heap->array[index]->frequency < heap->array[(index - 1) / 2]->frequency) {
        swap(&heap->array[index], &heap->array[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Function to extract the minimum node from the heap
Node* extractMin(Heap* heap) {
    Node* temp = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    heapify(heap, 0);
    return temp;
}

// Function to build the Huffman tree
Node* buildHuffmanTree(char characters[], int frequencies[], int size) {
    Heap* heap = createHeap();
    for (int i = 0; i < size; i++) {
        insertHeap(heap, createNode(characters[i], frequencies[i]));
    }

    while (heap->size > 1) {
        Node* left = extractMin(heap);
        Node* right = extractMin(heap);
        
        // Create a new internal node
        Node* internalNode = createNode('\0', left->frequency + right->frequency);
        internalNode->left = left;
        internalNode->right = right;

        insertHeap(heap, internalNode);
    }

    return extractMin(heap);
}

// Function to generate the Huffman codes
void generateCodes(Node* root, char* code, int top, Code codes[], int* codeIndex) {
    if (root->left) {
        code[top] = '0';
        generateCodes(root->left, code, top + 1, codes, codeIndex);
    }

    if (root->right) {
        code[top] = '1';
        generateCodes(root->right, code, top + 1, codes, codeIndex);
    }

    if (!root->left && !root->right) {
        code[top] = '\0';
        codes[*codeIndex].character = root->character;
        strcpy(codes[*codeIndex].code, code);
        (*codeIndex)++;
    }
}

// Function to encode the input string using Huffman coding
void encode(char* input, Code codes[], int codeCount, char* output) {
    output[0] = '\0';
    for (int i = 0; input[i]; i++) {
        for (int j = 0; j < codeCount; j++) {
            if (input[i] == codes[j].character) {
                strcat(output, codes[j].code);
                break;
            }
        }
    }
}

// Function to decode the Huffman encoded string
void decode(Node* root, char* encodedStr) {
    Node* current = root;
    for (int i = 0; encodedStr[i]; i++) {
        if (encodedStr[i] == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        if (!current->left && !current->right) {
            printf("%c", current->character);
            current = root;
        }
    }
    printf("\n");
}

// Main function to demonstrate Huffman coding
int main() {
    char input[] = "huffman coding is a compression algorithm";
    int frequency[MAX_TREE_NODES] = {0};
    char characters[MAX_TREE_NODES];
    int charCount = 0;

    // Count frequency of each character
    for (int i = 0; input[i]; i++) {
        if (frequency[(unsigned char)input[i]] == 0) {
            characters[charCount++] = input[i];
        }
        frequency[(unsigned char)input[i]]++;
    }

    // Build the Huffman tree and generate codes
    Node* root = buildHuffmanTree(characters, frequency, charCount);
    Code codes[MAX_TREE_NODES];
    int codeIndex = 0;
    char code[256];
    generateCodes(root, code, 0, codes, &codeIndex);

    // Encode the input string
    char encodedStr[1024];
    encode(input, codes, codeIndex, encodedStr);
    printf("Encoded String: %s\n", encodedStr);

    // Decode the encoded string
    printf("Decoded String: ");
    decode(root, encodedStr);

    return 0;
}