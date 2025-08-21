//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_PATH 1024

typedef struct Node {
    unsigned char character;
    unsigned frequency;
    struct Node* left;
    struct Node* right;
} Node;

typedef struct {
    Node* nodes[MAX_TREE_NODES];
    int size;
} MinHeap;

// Function prototype declarations
Node* createNode(unsigned char character, unsigned frequency);
MinHeap* createMinHeap();
void insertMinHeap(MinHeap* heap, Node* node);
Node* extractMin(MinHeap* heap);
void buildHuffmanTree(MinHeap* heap);
void printCodes(Node* root, char* code, int top);
void encode(char* input, char output[][MAX_PATH], int* outputSize);
void decode(Node* root, char* encodedData);
void freeTree(Node* root);

int main() {
    char input[] = "In the cyber neon city, data is currency. Protect it or perish.";
    
    int frequency[256] = {0};
    for (int i = 0; i < strlen(input); i++) {
        frequency[(unsigned char)input[i]]++;
    }

    MinHeap* heap = createMinHeap();
    for (int i = 0; i < 256; i++) {
        if (frequency[i]) {
            Node* newNode = createNode(i, frequency[i]);
            insertMinHeap(heap, newNode);
        }
    }
    
    buildHuffmanTree(heap);
    
    Node* root = extractMin(heap);
    
    printf("Cyberpunk Huffman Codes:\n");
    char code[MAX_PATH];
    printCodes(root, code, 0);
    
    char encodedData[MAX_PATH * 8]; // Enough space for encoding
    char finalOutput[256][MAX_PATH];
    int outputSize = 0;
    
    encode(input, finalOutput, &outputSize);
    
    printf("\nEncoded String:\n");
    for (int i = 0; i < outputSize; i++) {
        printf("%s", finalOutput[i]);
    }
    
    printf("\nOriginal String: ");
    decode(root, finalOutput[0]);
    
    freeTree(root);
    
    return 0;
}

Node* createNode(unsigned char character, unsigned frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

MinHeap* createMinHeap() {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->size = 0;
    return heap;
}

void insertMinHeap(MinHeap* heap, Node* node) {
    heap->nodes[heap->size++] = node;
    for (int i = heap->size - 1; i > 0; i--) {
        if (heap->nodes[i]->frequency < heap->nodes[(i - 1) / 2]->frequency) {
            Node* temp = heap->nodes[i];
            heap->nodes[i] = heap->nodes[(i - 1) / 2];
            heap->nodes[(i - 1) / 2] = temp;
        } else {
            break;
        }
    }
}

Node* extractMin(MinHeap* heap) {
    if (heap->size == 0) return NULL;
    Node* minNode = heap->nodes[0];
    heap->nodes[0] = heap->nodes[--heap->size];
    for (int i = 0; i < heap->size - 1; i++) {
        int smallest = i;
        if (2 * i + 1 < heap->size && heap->nodes[2 * i + 1]->frequency < heap->nodes[smallest]->frequency) {
            smallest = 2 * i + 1;
        }
        if (2 * i + 2 < heap->size && heap->nodes[2 * i + 2]->frequency < heap->nodes[smallest]->frequency) {
            smallest = 2 * i + 2;
        }
        if (smallest != i) {
            Node* temp = heap->nodes[i];
            heap->nodes[i] = heap->nodes[smallest];
            heap->nodes[smallest] = temp;
        } else {
            break;
        }
    }
    return minNode;
}

void buildHuffmanTree(MinHeap* heap) {
    while (heap->size > 1) {
        Node* left = extractMin(heap);
        Node* right = extractMin(heap);
        Node* newNode = createNode('\0', left->frequency + right->frequency);
        newNode->left = left;
        newNode->right = right;
        insertMinHeap(heap, newNode);
    }
}

void printCodes(Node* root, char* code, int top) {
    if (root->left) {
        code[top] = '0';
        printCodes(root->left, code, top + 1);
    }

    if (root->right) {
        code[top] = '1';
        printCodes(root->right, code, top + 1);
    }

    if (!(root->left || root->right)) {
        code[top] = '\0';
        printf("Character: '%c' Code: %s\n", root->character, code);
    }
}

void encode(char* input, char output[][MAX_PATH], int* outputSize) {
    char huffmanCodes[256][MAX_PATH] = {0};
    char current[MAX_PATH] = {0};
    snprintf(current, sizeof(current), "%s", input);
    
    int i = 0;
    while (current[i] != '\0') {
        strcat(output[*outputSize], huffmanCodes[(unsigned char)current[i]]);
        i++;
    }
    *outputSize += 1;
}

void decode(Node* root, char* encodedData) {
    Node* current = root;
    for (int i = 0; encodedData[i] != '\0'; i++) {
        current = (encodedData[i] == '0') ? current->left : current->right;
        if (!(current->left || current->right)) {
            printf("%c", current->character);
            current = root;
        }
    }
    printf("\n");
}

void freeTree(Node* root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}