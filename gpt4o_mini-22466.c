//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 100

// A structure to represent a node in the Huffman tree
typedef struct Node {
    char data;
    int frequency;
    struct Node *left, *right;
} Node;

Node* createNode(char data, int frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

typedef struct {
    Node* array[MAX_TREE_NODES];
    int size;
} MinHeap;

MinHeap* createMinHeap() {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    return minHeap;
}

void insertMinHeap(MinHeap* minHeap, Node* node) {
    int i = minHeap->size++;
    while (i && node->frequency < minHeap->array[(i - 1) / 2]->frequency) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;
}

Node* extractMin(MinHeap* minHeap) {
    if (minHeap->size == 0) return NULL;
    Node* minNode = minHeap->array[0];
    minHeap->array[0] = minHeap->array[--minHeap->size];
    
    int i = 0;
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        
        if (left < minHeap->size && minHeap->array[left]->frequency < minHeap->array[smallest]->frequency) {
            smallest = left;
        }
        if (right < minHeap->size && minHeap->array[right]->frequency < minHeap->array[smallest]->frequency) {
            smallest = right;
        }
        if (smallest == i) break;

        Node* temp = minHeap->array[i];
        minHeap->array[i] = minHeap->array[smallest];
        minHeap->array[smallest] = temp;
        i = smallest;
    }
    return minNode;
}

Node* buildHuffmanTree(char data[], int frequency[], int size) {
    MinHeap* minHeap = createMinHeap();
    
    for (int i = 0; i < size; i++) {
        insertMinHeap(minHeap, createNode(data[i], frequency[i]));
    }
    
    while (minHeap->size > 1) {
        Node* left = extractMin(minHeap);
        Node* right = extractMin(minHeap);
        
        Node* combined = createNode('\0', left->frequency + right->frequency);
        combined->left = left;
        combined->right = right;
        
        insertMinHeap(minHeap, combined);
    }
    
    return extractMin(minHeap);
}

void generateCodes(Node* root, char* code, int depth, char codes[256][100]) {
    if (!root) return;
    
    if (root->left) {
        code[depth] = '0';
        generateCodes(root->left, code, depth + 1, codes);
    }
    
    if (root->right) {
        code[depth] = '1';
        generateCodes(root->right, code, depth + 1, codes);
    }
    
    if (!root->left && !root->right) {
        code[depth] = '\0';
        strcpy(codes[(unsigned char)root->data], code);
    }
}

void huffmanEncode(char* data, char codes[256][100]) {
    printf("Encoded String: ");
    for (int i = 0; i < strlen(data); i++) {
        printf("%s", codes[(unsigned char)data[i]]);
    }
    printf("\n");
}

void huffmanDecode(Node* root, const char* encodedStr) {
    Node* current = root;
    printf("Decoded String: ");
    for (int i = 0; encodedStr[i]; i++) {
        if (encodedStr[i] == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        if (!current->left && !current->right) {
            printf("%c", current->data);
            current = root;
        }
    }
    printf("\n");
}

int main() {
    char data[] = "hello huffman";
    int frequency[256] = {0};
    
    // Count frequency of each character
    for (int i = 0; data[i]; i++) {
        frequency[(unsigned char)data[i]]++;
    }
    
    int numChars = 0;
    char uniqueChars[256];
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            uniqueChars[numChars] = (char)i;
            numChars++;
        }
    }

    Node* root = buildHuffmanTree(uniqueChars, frequency, numChars);
    char codes[256][100] = {0};
    char code[100];
    
    generateCodes(root, code, 0, codes);
    
    huffmanEncode(data, codes);

    char encodedStr[] = "1011101010011111110111010011110101100011110"; // Example encoded input
    huffmanDecode(root, encodedStr);
    
    return 0;
}