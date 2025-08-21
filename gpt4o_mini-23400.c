//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

typedef struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
} Node;

typedef struct PriorityQueue {
    Node **array;
    int size;
} PriorityQueue;

Node* createNode(char character, unsigned frequency) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->left = newNode->right = NULL;
    newNode->character = character;
    newNode->frequency = frequency;
    return newNode;
}

PriorityQueue* createQueue(int capacity) {
    PriorityQueue *q = (PriorityQueue *)malloc(sizeof(PriorityQueue));
    q->size = 0;
    q->array = (Node**)malloc(capacity * sizeof(Node*));
    return q;
}

void swapNodes(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(PriorityQueue *q, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < q->size && q->array[left]->frequency < q->array[smallest]->frequency)
        smallest = left;

    if (right < q->size && q->array[right]->frequency < q->array[smallest]->frequency)
        smallest = right;

    if (smallest != idx) {
        swapNodes(&q->array[smallest], &q->array[idx]);
        minHeapify(q, smallest);
    }
}

Node* extractMin(PriorityQueue *q) {
    if (q->size == 0)
        return NULL;

    Node *temp = q->array[0];
    q->array[0] = q->array[q->size - 1];
    q->size--;
    minHeapify(q, 0);
    return temp;
}

void insertNode(PriorityQueue *q, Node *node) {
    q->size++;
    int i = q->size - 1;
    while (i && node->frequency < q->array[(i - 1) / 2]->frequency) {
        q->array[i] = q->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    q->array[i] = node;
}

void buildHuffmanTree(char data[], int freq[], int size) {
    PriorityQueue *q = createQueue(size);
    for (int i = 0; i < size; i++) {
        insertNode(q, createNode(data[i], freq[i]));
    }

    while (q->size != 1) {
        Node *left = extractMin(q);
        Node *right = extractMin(q);
        Node *top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;
        insertNode(q, top);
    }

    Node *root = extractMin(q);
    // The root now represents the complete Huffman tree
    // Print Huffman codes
    char arr[MAX_TREE_NODES];
    int top = 0;
    printCodes(root, arr, top);
}

void printCodes(Node *root, char arr[], int top) {
    if (root->left) {
        arr[top] = '0';
        printCodes(root->left, arr, top + 1);
    }

    if (root->right) {
        arr[top] = '1';
        printCodes(root->right, arr, top + 1);
    }

    if (!root->left && !root->right) {
        printf("%c: ", root->character);
        for (int i = 0; i < top; i++)
            printf("%c", arr[i]);
        printf("\n");
    }
}

int main() {
    char data[] = "huffman coding example";
    int freq[MAX_TREE_NODES] = {0};

    for (int i = 0; i < strlen(data); i++) {
        freq[(unsigned char)data[i]]++;
    }

    int size = 0;
    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (freq[i] > 0) size++;
    }
    
    buildHuffmanTree(data, freq, size);
    return 0;
}