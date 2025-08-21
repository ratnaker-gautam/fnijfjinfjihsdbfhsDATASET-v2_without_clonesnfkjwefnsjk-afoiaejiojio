//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 100
#define MAX_CHARACTERS 256
#define MAX_PLAYERS 10

// A node of the Huffman tree
struct Node {
    char character;
    unsigned frequency;
    struct Node* left;
    struct Node* right;
};

// A min-heap to store the leaf nodes of the Huffman tree
struct MinHeap {
    int size;
    int capacity;
    struct Node** array;
};

// Function to create a new min-heap node
struct Node* createNode(char character, unsigned frequency) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->left = newNode->right = NULL;
    newNode->character = character;
    newNode->frequency = frequency;
    return newNode;
}

// Function to create a min-heap of given capacity
struct MinHeap* createMinHeap(int capacity) {
    struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (struct Node**)malloc(minHeap->capacity * sizeof(struct Node*));
    return minHeap;
}

// Function to swap two nodes
void swapNode(struct Node** a, struct Node** b) {
    struct Node* temp = *a;
    *a = *b;
    *b = temp;
}

// Function to heapify the min-heap
void minHeapify(struct MinHeap* minHeap, int idx) {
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

// Function to check if the size of the heap is one
int isSizeOne(struct MinHeap* minHeap) {
    return (minHeap->size == 1);
}

// Function to extract the minimum value node from the min-heap
struct Node* extractMin(struct MinHeap* minHeap) {
    struct Node* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

// Function to insert a new node to the min-heap
void insertMinHeap(struct MinHeap* minHeap, struct Node* node) {
    ++minHeap->size;
    int i = minHeap->size - 1;

    while (i && node->frequency < minHeap->array[(i - 1) / 2]->frequency) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;
}

// Function to build the min-heap
void buildMinHeap(struct MinHeap* minHeap) {
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

// Function to create and build the Huffman tree
struct Node* buildHuffmanTree(char characters[], int frequencies[], int size) {
    struct Node* left, * right, * top;
    struct MinHeap* minHeap = createMinHeap(size);

    for (int i = 0; i < size; ++i) {
        minHeap->array[i] = createNode(characters[i], frequencies[i]);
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

// Function to print the codes from the Huffman tree
void printCodes(struct Node* root, int arr[], int top) {
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }
    if (!(root->left) && !(root->right)) {
        printf("Character: %c -> ", root->character);
        for (int i = 0; i < top; ++i)
            printf("%d", arr[i]);
        printf("\n");
    }
}

// Wrapper function to encode characters
void encode(char characters[], int frequencies[], int size) {
    struct Node* root = buildHuffmanTree(characters, frequencies, size);
    int arr[MAX_TREE_HEIGHT], top = 0;
    printf("Huffman Codes:\n");
    printCodes(root, arr, top);
}

// Function to decode a string of bits
void decode(struct Node* root, char* str) {
    struct Node* curr = root;
    printf("Decoded string: ");
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == '0')
            curr = curr->left;
        else
            curr = curr->right;

        if (!(curr->left) && !(curr->right)) {
            printf("%c", curr->character);
            curr = root;
        }
    }
    printf("\n");
}

// Main program to handle multiplayer input
int main() {
    printf("Welcome to the Multiplayer Huffman Coding Game!\n");
    printf("How many players are participating (maximum %d)? ", MAX_PLAYERS);
    int playerCount;
    scanf("%d", &playerCount);
    if (playerCount > MAX_PLAYERS || playerCount < 1) {
        printf("Invalid number of players. Exiting.\n");
        return 1;
    }

    for (int i = 0; i < playerCount; i++) {
        printf("\n--- Player %d Phase ---\n", i + 1);
        char characters[MAX_CHARACTERS];
        int frequencies[MAX_CHARACTERS];
        int size;

        printf("Enter number of unique characters: ");
        scanf("%d", &size);

        printf("Enter characters and their frequencies (e.g., a 5): \n");
        for (int j = 0; j < size; j++) {
            scanf(" %c %d", &characters[j], &frequencies[j]);
        }

        encode(characters, frequencies, size);

        char input[100];
        printf("Enter the binary string to decode: ");
        scanf("%s", input);

        struct Node* root = buildHuffmanTree(characters, frequencies, size);
        decode(root, input);
    }

    printf("Thank you for playing the Multiplayer Huffman Coding Game!\n");
    return 0;
}