//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 100
#define MAX_CHAR 256

// A node in the Huffman tree
struct Node {
    char ch;
    unsigned freq;
    struct Node *left, *right;
};

// Create a new node
struct Node* createNode(char ch, unsigned freq) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

// A comparison function for the priority queue
int compare(const void *a, const void *b) {
    return ((struct Node*)a)->freq - ((struct Node*)b)->freq;
}

// Build the Huffman tree
struct Node* buildHuffmanTree(char data[], int freq[], int size) {
    struct Node** nodes = (struct Node**)malloc(size * sizeof(struct Node*));
    for (int i = 0; i < size; i++)
        nodes[i] = createNode(data[i], freq[i]);

    while (size > 1) {
        // Sort the nodes based on frequency
        qsort(nodes, size, sizeof(struct Node*), compare);
        
        // Pick the two smallest nodes
        struct Node* left = nodes[0];
        struct Node* right = nodes[1];

        // Create a new internal node with these two nodes as children
        struct Node* newNode = createNode('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        // Replace the two nodes with the new internal node
        nodes[0] = newNode;
        for (int i = 1; i < size - 1; i++)
            nodes[i] = nodes[i + 1];

        size--;
    }

    struct Node* root = nodes[0];
    free(nodes);
    return root;
}

// Print the Huffman codes using the DFS traversal
void printHuffmanCodes(struct Node* root, char* arr, int top) {
    if (root->left) {
        arr[top] = '0';
        printHuffmanCodes(root->left, arr, top + 1);
    }

    if (root->right) {
        arr[top] = '1';
        printHuffmanCodes(root->right, arr, top + 1);
    }

    if (!root->left && !root->right) {
        arr[top] = '\0';
        printf("%c: %s\n", root->ch, arr);
    }
}

// Function to calculate frequencies of characters
void calculateFrequencies(const char *str, char data[], int freq[], int *size) {
    int count[MAX_CHAR] = {0};
    for (int i = 0; str[i]; i++) {
        count[(unsigned char)str[i]]++;
    }

    *size = 0;
    for (int i = 0; i < MAX_CHAR; i++) {
        if (count[i]) {
            data[*size] = (char)i;
            freq[*size] = count[i];
            (*size)++;
        }
    }
}

// Main function
int main() {
    char str[] = "hello huffman coding in c";
    char data[MAX_CHAR];
    int freq[MAX_CHAR];
    int size;

    calculateFrequencies(str, data, freq, &size);
    
    struct Node* root = buildHuffmanTree(data, freq, size);
    
    char arr[MAX_TREE_HEIGHT];
    printf("Huffman Codes:\n");
    printHuffmanCodes(root, arr, 0);
    
    return 0;
}