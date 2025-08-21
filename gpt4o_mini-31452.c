//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 100
#define MAX_CHAR 256

struct MinHeapNode {
    char data;
    unsigned freq;
    struct MinHeapNode *left, *right;
};

struct MinHeap {
    unsigned size;
    unsigned capacity;
    struct MinHeapNode** array;
};

struct MinHeapNode* createNode(char data, unsigned freq) {
    struct MinHeapNode* temp = (struct MinHeapNode*)malloc(sizeof(struct MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

struct MinHeap* createMinHeap(unsigned capacity) {
    struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (struct MinHeapNode**)malloc(minHeap->capacity * sizeof(struct MinHeapNode*));
    return minHeap;
}

void swapMinHeapNode(struct MinHeapNode** a, struct MinHeapNode** b) {
    struct MinHeapNode* temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(struct MinHeap* minHeap, int idx) {
    int smallest = idx;
    int leftChild = 2 * idx + 1;
    int rightChild = 2 * idx + 2;

    if (leftChild < minHeap->size && minHeap->array[leftChild]->freq < minHeap->array[smallest]->freq)
        smallest = leftChild;

    if (rightChild < minHeap->size && minHeap->array[rightChild]->freq < minHeap->array[smallest]->freq)
        smallest = rightChild;

    if (smallest != idx) {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

int isSizeOne(struct MinHeap* minHeap) {
    return (minHeap->size == 1);
}

struct MinHeapNode* removeMin(struct MinHeap* minHeap) {
    struct MinHeapNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(struct MinHeap* minHeap, struct MinHeapNode* minHeapNode) {
    ++minHeap->size;
    int i = minHeap->size - 1;

    while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = minHeapNode;
}

void buildMinHeap(struct MinHeap* minHeap) {
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

void printCodes(struct MinHeapNode* root, int arr[], int top, char codes[MAX_CHAR][MAX_CHAR]) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1, codes);
    }
    if (!root->left && !root->right) {
        codes[(unsigned char)root->data][0] = '\0';
        itoa(arr, top, codes[(unsigned char)root->data]);
    }
}

void HuffmanCodes(char data[], int freq[], int size) {
    struct MinHeapNode* left, * right, * top;
    struct MinHeap* minHeap = createMinHeap(size);

    for (int i = 0; i < size; ++i)
        insertMinHeap(minHeap, createNode(data[i], freq[i]));

    buildMinHeap(minHeap);

    while (!isSizeOne(minHeap)) {
        left = removeMin(minHeap);
        right = removeMin(minHeap);
        top = createNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }

    int arr[MAX_TREE_HEIGHT], topIndex = 0;
    char codes[MAX_CHAR][MAX_CHAR] = { {0} };
    printCodes(removeMin(minHeap), arr, topIndex, codes);

    printf("Character Codes:\n");
    for (int i = 0; i < MAX_CHAR; ++i) {
        if (codes[i][0] != '\0')
            printf("'%c': %s\n", i, codes[i]);
    }
}

void itoa(int* arr, int n, char* str) {
    for (int i = 0; i < n; i++) {
        str[i] = arr[i] + '0';
    }
    str[n] = '\0';
}

int main() {
    char text[] = "hello huffman coding example";
    int freq[MAX_CHAR] = { 0 };
    int size = 0;

    // Calculate frequency of each character
    for (int i = 0; text[i] != '\0'; i++) {
        if (freq[(unsigned char)text[i]] == 0) {
            size++;
        }
        freq[(unsigned char)text[i]]++;
    }

    char data[MAX_CHAR];
    int index = 0;

    // Collect characters and their frequencies
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i]) {
            data[index] = (char)i;
            index++;
        }
    }

    HuffmanCodes(data, freq, size);
    
    return 0;
}