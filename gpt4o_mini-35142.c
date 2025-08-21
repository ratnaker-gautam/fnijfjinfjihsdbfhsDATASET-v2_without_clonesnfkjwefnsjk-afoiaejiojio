//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_CODE_LEN 256

typedef struct HuffmanNode {
    char character;
    unsigned frequency;
    struct HuffmanNode *left;
    struct HuffmanNode *right;
} HuffmanNode;

typedef struct MinHeap {
    int size;
    int capacity;
    HuffmanNode **array;
} MinHeap;

HuffmanNode* createNode(char character, unsigned frequency) {
    HuffmanNode* node = (HuffmanNode*) malloc(sizeof(HuffmanNode));
    node->left = node->right = NULL;
    node->character = character;
    node->frequency = frequency;
    return node;
}

MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = (MinHeap*) malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (HuffmanNode**) malloc(capacity * sizeof(HuffmanNode*));
    return minHeap;
}

void swapNode(HuffmanNode** a, HuffmanNode** b) {
    HuffmanNode* temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->frequency < minHeap->array[smallest]->frequency)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->frequency < minHeap->array[smallest]->frequency)
        smallest = right;

    if (smallest != idx) {
        swapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

HuffmanNode* extractMin(MinHeap* minHeap) {
    HuffmanNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    minHeap->size--;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap* minHeap, HuffmanNode* node) {
    minHeap->size++;
    int i = minHeap->size - 1;
    while (i && node->frequency < minHeap->array[(i - 1) / 2]->frequency) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;
}

int isSizeOne(MinHeap* minHeap) {
    return (minHeap->size == 1);
}

HuffmanNode* buildHuffmanTree(char data[], int freq[], int size) {
    HuffmanNode *left, *right, *top;

    MinHeap* minHeap = createMinHeap(size);

    for (int i = 0; i < size; ++i)
        insertMinHeap(minHeap, createNode(data[i], freq[i]));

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

void generateCodes(HuffmanNode* root, int arr[], int top, char codes[MAX_TREE_NODES][MAX_CODE_LEN]) {
    if (root->left) {
        arr[top] = 0;
        generateCodes(root->left, arr, top + 1, codes);
    }

    if (root->right) {
        arr[top] = 1;
        generateCodes(root->right, arr, top + 1, codes);
    }

    if (!root->left && !root->right) {
        codes[(unsigned char)root->character][0] = '\0';
        for (int i = 0; i < top; i++) {
            codes[(unsigned char)root->character][i] = arr[i] + '0';
        }
        codes[(unsigned char)root->character][top] = '\0';
    }
}

void printCodes(char codes[MAX_TREE_NODES][MAX_CODE_LEN]) {
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (codes[i][0] != '\0') {
            printf("%c: %s\n", i, codes[i]);
        }
    }
}

void compressFile(const char *input, const char *output) {
    int freq[MAX_TREE_NODES] = {0};
    char codes[MAX_TREE_NODES][MAX_CODE_LEN] = {{0}};
    int arr[MAX_CODE_LEN], top = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        freq[(unsigned char)input[i]]++;
    }

    char data[MAX_TREE_NODES];
    int uniqueChars = 0;

    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (freq[i]) {
            data[uniqueChars] = (char)i;
            uniqueChars++;
        }
    }

    HuffmanNode* root = buildHuffmanTree(data, freq, uniqueChars);
    generateCodes(root, arr, top, codes);
    
    FILE *fout = fopen(output, "wb");
    if (!fout) {
        perror("File opening failed");
        return;
    }

    for (int i = 0; input[i] != '\0'; i++) {
        fputs(codes[(unsigned char)input[i]], fout);
    }

    fclose(fout);
    printf("File compressed successfully.\n");
}

int main() {
    const char *inputString = "hello huffman coding";
    const char *outputFile = "output.huff";

    compressFile(inputString, outputFile);

    return 0;
}