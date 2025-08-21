//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 10
#define MAX_CHAR 256

typedef struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
} Node;

Node* createNode(char character, unsigned frequency) {
    Node* node = (Node *)malloc(sizeof(Node));
    node->left = node->right = NULL;
    node->character = character;
    node->frequency = frequency;
    return node;
}

void swap(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(Node *arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left]->frequency < arr[smallest]->frequency) {
        smallest = left;
    }
    if (right < n && arr[right]->frequency < arr[smallest]->frequency) {
        smallest = right;
    }
    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        minHeapify(arr, n, smallest);
    }
}

Node* buildHuffmanTree(char characters[], int frequencies[], int size) {
    Node *minHeap[MAX_CHAR];
    for (int i = 0; i < size; i++) {
        minHeap[i] = createNode(characters[i], frequencies[i]);
    }

    int n = size;
    while (n > 1) {
        minHeapify(minHeap, n, 0);
        Node *left = minHeap[0];
        minHeap[0] = minHeap[n - 1];
        n--;

        minHeapify(minHeap, n, 0);
        Node *right = minHeap[0];
        minHeap[0] = minHeap[n - 1];
        n--;

        Node *newNode = createNode('\0', left->frequency + right->frequency);
        newNode->left = left;
        newNode->right = right;
        minHeap[n++] = newNode;
    }
    return minHeap[0];
}

void printCodes(Node *node, int arr[], int top) {
    if (node->left) {
        arr[top] = 0;
        printCodes(node->left, arr, top + 1);
    }
    if (node->right) {
        arr[top] = 1;
        printCodes(node->right, arr, top + 1);
    }
    if (!node->left && !node->right) {
        printf("%c: ", node->character);
        for (int i = 0; i < top; i++)
            printf("%d", arr[i]);
        printf("\n");
    }
}

void freeTree(Node *node) {
    if (node) {
        freeTree(node->left);
        freeTree(node->right);
        free(node);
    }
}

int main() {
    char str[100];
    printf("Enter a string to encode: ");
    fgets(str, sizeof(str), stdin);
    
    int frequencies[MAX_CHAR] = {0};
    int size = 0;
    int n = strlen(str);
    
    for (int i = 0; i < n; i++) {
        if (str[i] < ' ' || str[i] > '~') continue; // Ignore non-printable characters
        frequencies[(unsigned char)str[i]]++;
    }

    char characters[MAX_CHAR];
    for (int i = 0; i < MAX_CHAR; i++) {
        if (frequencies[i]) {
            characters[size] = (char)i;
            size++;
        }
    }
    
    Node *root = buildHuffmanTree(characters, frequencies, size);
    int arr[MAX_TREE_HEIGHT], top = 0;
    
    printf("Huffman Codes:\n");
    printCodes(root, arr, top);
    
    freeTree(root);
    return 0;
}