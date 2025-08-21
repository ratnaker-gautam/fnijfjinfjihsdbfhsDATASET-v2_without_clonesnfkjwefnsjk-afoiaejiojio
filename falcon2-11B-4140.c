//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

// A struct for the Huffman tree
struct HuffmanNode {
    int frequency;
    char character;
    struct HuffmanNode* left;
    struct HuffmanNode* right;
};

// A function to create a new Huffman node
struct HuffmanNode* newHuffmanNode(int frequency, char character) {
    struct HuffmanNode* newNode = (struct HuffmanNode*) malloc(sizeof(struct HuffmanNode));
    newNode->frequency = frequency;
    newNode->character = character;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// A function to build the Huffman tree using a priority queue
struct HuffmanNode* buildHuffmanTree(struct HuffmanNode* nodes[], int numNodes, int numCharacters) {
    struct HuffmanNode* tree[numCharacters];
    int frequencies[numCharacters];
    int i, j, k, l;
    
    // Initialize frequencies and tree
    for (i = 0; i < numCharacters; i++) {
        frequencies[i] = INT_MIN;
        tree[i] = NULL;
    }
    
    // Sort the nodes based on their frequencies
    for (i = 0; i < numNodes; i++) {
        for (j = i + 1; j < numNodes; j++) {
            if (nodes[j]->frequency > nodes[i]->frequency) {
                struct HuffmanNode* temp = nodes[i];
                nodes[i] = nodes[j];
                nodes[j] = temp;
            }
        }
    }
    
    // Build the tree using a priority queue
    struct HuffmanNode* queue[numNodes];
    int head = 0;
    for (i = 0; i < numNodes; i++) {
        queue[head++] = nodes[i];
    }
    
    while (head > 1) {
        int left = head / 2;
        int right = left + 1;
        
        // Pop the left and right nodes from the queue
        struct HuffmanNode* leftNode = queue[left];
        struct HuffmanNode* rightNode = queue[right];
        queue[left] = NULL;
        queue[right] = NULL;
        
        // Create a new node for the merged frequency and character
        int mergedFrequency = leftNode->frequency + rightNode->frequency;
        char mergedCharacter = leftNode->character + rightNode->character;
        struct HuffmanNode* newNode = newHuffmanNode(mergedFrequency, mergedCharacter);
        
        // Set the left and right child of the new node to the left and right nodes
        newNode->left = leftNode;
        newNode->right = rightNode;
        
        // Push the new node back to the queue
        queue[head++] = newNode;
    }
    
    // Copy the tree to the result array
    struct HuffmanNode* result[numCharacters];
    for (i = 0; i < numCharacters; i++) {
        result[i] = tree[i];
    }
    
    return result;
}

// A function to compress a string using the Huffman tree
void compressString(char* input, struct HuffmanNode* tree, char* output) {
    struct HuffmanNode* node = tree;
    
    // Iterate through the input string
    while (*input!= '\0') {
        while (node!= NULL) {
            if (node->character == *input) {
                strcat(output, (char*) node->character);
                *input = '\0';
                return;
            }
            node = node->left;
        }
        
        // Add a new node to the queue
        struct HuffmanNode* newNode = newHuffmanNode(1, *input);
        newNode->left = NULL;
        newNode->right = NULL;
        
        // Push the new node to the queue
        node = newNode;
    }
}

int main() {
    char input[] = "the quick brown fox jumps over the lazy dog";
    int numCharacters = strlen(input);
    int numNodes = numCharacters + 1;
    struct HuffmanNode* nodes[numNodes];
    
    // Initialize the frequencies and nodes
    for (int i = 0; i < numCharacters; i++) {
        nodes[i] = newHuffmanNode(0, input[i]);
    }
    
    // Initialize the input string
    char* inputString = (char*) malloc(numCharacters * sizeof(char));
    strcpy(inputString, input);
    
    // Build the Huffman tree
    struct HuffmanNode* tree = buildHuffmanTree(nodes, numNodes, numCharacters);
    
    // Compress the input string using the Huffman tree
    char* outputString = (char*) malloc(numCharacters * sizeof(char));
    compressString(inputString, tree, outputString);
    
    // Print the compressed string
    printf("Compressed string: %s\n", outputString);
    
    // Free the memory allocated
    free(inputString);
    free(outputString);
    free(tree);
    
    return 0;
}