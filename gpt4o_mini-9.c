//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_NODES 256

// Structure for a node in the Huffman tree
typedef struct Node {
    char character;
    int frequency;
    struct Node *left;
    struct Node *right;
} Node;

// Structure for a priority queue
typedef struct PriorityQueue {
    Node *nodes[MAX_TREE_NODES];
    int size;
} PriorityQueue;

// Function prototypes
Node* createNode(char character, int frequency);
PriorityQueue* createPriorityQueue();
void insert(PriorityQueue *queue, Node *node);
Node* extractMin(PriorityQueue *queue);
int isLeaf(Node *node);
void buildHuffmanTree(const char *text);
void printHuffmanCodes(Node *root, char *code, int top);
void freeTree(Node *node);

int main() {
    const char *text = "Huffman coding is a data compression algorithm.";
    
    buildHuffmanTree(text);

    return 0;
}

// Function to create a new node
Node* createNode(char character, int frequency) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to create a priority queue
PriorityQueue* createPriorityQueue() {
    PriorityQueue *queue = (PriorityQueue *)malloc(sizeof(PriorityQueue));
    queue->size = 0;
    return queue;
}

// Function to insert a node into the priority queue
void insert(PriorityQueue *queue, Node *node) {
    if (queue->size < MAX_TREE_NODES) {
        queue->nodes[queue->size++] = node;
        // Bubble up
        for (int i = queue->size - 1; i > 0; i--) {
            if (queue->nodes[i]->frequency < queue->nodes[(i - 1) / 2]->frequency) {
                Node *temp = queue->nodes[i];
                queue->nodes[i] = queue->nodes[(i - 1) / 2];
                queue->nodes[(i - 1) / 2] = temp;
            } else {
                break;
            }
        }
    }
}

// Function to extract the node with the smallest frequency
Node* extractMin(PriorityQueue *queue) {
    if (queue->size == 0) return NULL;
    
    Node *minNode = queue->nodes[0];
    queue->nodes[0] = queue->nodes[--queue->size];

    // Bubble down
    for (int i = 0; (2 * i + 1) < queue->size;) {
        int smallest = 2 * i + 1;

        if ((2 * i + 2) < queue->size && 
            queue->nodes[2 * i + 2]->frequency < queue->nodes[smallest]->frequency) {
            smallest = 2 * i + 2;
        }

        if (queue->nodes[i]->frequency <= queue->nodes[smallest]->frequency) break;

        Node *temp = queue->nodes[i];
        queue->nodes[i] = queue->nodes[smallest];
        queue->nodes[smallest] = temp;

        i = smallest;
    }
    
    return minNode;
}

// Function to check if a node is a leaf
int isLeaf(Node *node) {
    return (node->left == NULL && node->right == NULL);
}

// Function to build Huffman tree from text
void buildHuffmanTree(const char *text) {
    int frequency[MAX_TREE_NODES] = {0};

    // Calculate frequency of each character
    for (size_t i = 0; i < strlen(text); i++) {
        frequency[(unsigned char)text[i]]++;
    }

    PriorityQueue *queue = createPriorityQueue();

    for (int i = 0; i < MAX_TREE_NODES; i++) {
        if (frequency[i] > 0) {
            insert(queue, createNode(i, frequency[i]));
        }
    }

    while (queue->size > 1) {
        Node *left = extractMin(queue);
        Node *right = extractMin(queue);
        Node *sumNode = createNode('\0', left->frequency + right->frequency);
        sumNode->left = left;
        sumNode->right = right;
        insert(queue, sumNode);
    }

    Node *root = extractMin(queue);
    char code[MAX_TREE_NODES];
    printHuffmanCodes(root, code, 0);
    freeTree(root);
}

// Function to print Huffman codes
void printHuffmanCodes(Node *root, char *code, int top) {
    if (root->left) {
        code[top] = '0';
        printHuffmanCodes(root->left, code, top + 1);
    }

    if (root->right) {
        code[top] = '1';
        printHuffmanCodes(root->right, code, top + 1);
    }

    if (isLeaf(root)) {
        printf("%c: ", root->character);
        for (int i = 0; i < top; i++) {
            printf("%c", code[i]);
        }
        printf("\n");
    }
}

// Function to free the Huffman tree
void freeTree(Node *node) {
    if (node) {
        freeTree(node->left);
        freeTree(node->right);
        free(node);
    }
}