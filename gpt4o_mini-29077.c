//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256
#define MAX_CODE_LENGTH 50

typedef struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
} Node;

Node* createNode(char character, unsigned frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

typedef struct MinHeap {
    unsigned size;
    unsigned capacity;
    Node* array[MAX_TREE_NODES];
} MinHeap;

MinHeap* createMinHeap(unsigned capacity) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    return minHeap;
}

void swapNode(Node** a, Node** b) {
    Node* t = *a;
    *a = *b;
    *b = t;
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

int isSizeOne(MinHeap* minHeap) {
    return (minHeap->size == 1);
}

Node* extractMin(MinHeap* minHeap) {
    Node* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap* minHeap, Node* newNode) {
    ++minHeap->size;
    int i = minHeap->size - 1;
    while (i && newNode->frequency < minHeap->array[(i - 1) / 2]->frequency) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = newNode;
}

void buildMinHeap(MinHeap* minHeap) {
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

Node* buildHuffmanTree(char data[], int freq[], int size) {
    Node *left, *right, *top;
    MinHeap* minHeap = createMinHeap(size);

    for (int i = 0; i < size; ++i) {
        minHeap->array[i] = createNode(data[i], freq[i]);
    }
    minHeap->size = size;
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

void printCodes(Node* root, int arr[], int top, char codes[][MAX_CODE_LENGTH]) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1, codes);
    }
    if (!root->left && !root->right) {
        codes[(unsigned char)root->character][0] = '\0';
        for (int i = 0; i < top; ++i) {
            char buffer[2];
            buffer[0] = arr[i] + '0';
            buffer[1] = '\0';
            strcat(codes[(unsigned char)root->character], buffer);
        }
    }
}

void encode(char str[], char codes[][MAX_CODE_LENGTH]) {
    printf("Encoded string: ");
    for (int i = 0; str[i]; ++i) {
        printf("%s", codes[(unsigned char)str[i]]);
    }
    printf("\n");
}

void decode(Node* root, char* encodedStr) {
    printf("Decoded string: ");
    Node* current = root;
    for (int i = 0; encodedStr[i]; ++i) {
        if (encodedStr[i] == '0')
            current = current->left;
        else
            current = current->right;

        if (!current->left && !current->right) {
            printf("%c", current->character);
            current = root;
        }
    }
    printf("\n");
}

int main() {
    char str[] = "hello huffman encoding";
    int freq[MAX_TREE_NODES] = {0};
    char codes[MAX_TREE_NODES][MAX_CODE_LENGTH] = {0};

    for (int i = 0; str[i]; ++i) {
        freq[(unsigned char)str[i]]++;
    }

    char data[MAX_TREE_NODES];
    int size = 0;
    for (int i = 0; i < MAX_TREE_NODES; ++i) {
        if (freq[i]) {
            data[size] = (char)i;
            size++;
        }
    }

    Node* root = buildHuffmanTree(data, freq, size);
    int arr[MAX_CODE_LENGTH], top = 0;
    printCodes(root, arr, top, codes);
    encode(str, codes);

    // For decoding example, encode the string
    char encodedStr[] = "110000011001111010100101011111011";
    decode(root, encodedStr);

    return 0;
}