//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A Huffman tree node
struct HuffmanNode {
    char data;
    unsigned frequency;
    struct HuffmanNode *left, *right;
};

// A utility function to create a new Huffman node
struct HuffmanNode *newNode(char data, unsigned frequency) {
    struct HuffmanNode *node = malloc(sizeof(struct HuffmanNode));
    node->data = data;
    node->frequency = frequency;
    node->left = node->right = NULL;
    return node;
}

// A utility function to compare two Huffman nodes based on their frequency
int compare(struct HuffmanNode *a, struct HuffmanNode *b) {
    return (a->frequency - b->frequency);
}

// A utility function to print the codes of the Huffman tree
void printCodes(struct HuffmanNode *root, char *code, unsigned top) {
    if (root->left) {
        code[top] = '0';
        printCodes(root->left, code, top + 1);
    }
    if (root->right) {
        code[top] = '1';
        printCodes(root->right, code, top + 1);
    }
    if (!root->left && !root->right) {
        printf("%c: %s\n", root->data, code);
    }
}

// A utility function to build a min heap of Huffman nodes
void buildMinHeap(struct HuffmanNode *nodes[], int n) {
    for (int i = 0; i < n; ++i) {
        nodes[i] = newNode(nodes[i]->data, nodes[i]->frequency);
    }
    for (int i = n / 2 - 1; i >= 0; --i) {
        minHeapify(nodes, i, n);
    }
}

// A utility function to min heapify a given subtree of a min heap
void minHeapify(struct HuffmanNode *nodes[], int i, int n) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && nodes[left]->frequency < nodes[smallest]->frequency) {
        smallest = left;
    }
    if (right < n && nodes[right]->frequency < nodes[smallest]->frequency) {
        smallest = right;
    }
    if (smallest != i) {
        struct HuffmanNode *temp = nodes[i];
        nodes[i] = nodes[smallest];
        nodes[smallest] = temp;
        minHeapify(nodes, smallest, n);
    }
}

// A utility function to check if a given array of Huffman nodes contains only one node
int isLeaf(struct HuffmanNode *nodes[], int n) {
    for (int i = 1; i < n; ++i) {
        if (nodes[i]->left || nodes[i]->right) {
            return 0;
        }
    }
    return 1;
}

// A utility function to create a Huffman tree from a given array of Huffman nodes
struct HuffmanNode *createHuffmanTree(struct HuffmanNode *nodes[], int n) {
    buildMinHeap(nodes, n);
    while (!isLeaf(nodes, n)) {
        struct HuffmanNode *left = nodes[0];
        struct HuffmanNode *right = nodes[1];
        struct HuffmanNode *top = newNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;
        nodes[0] = top;
        nodes[1] = nodes[n - 1];
        --n;
        minHeapify(nodes, 0, n);
    }
    return nodes[0];
}

// A utility function to free the Huffman tree
void freeHuffmanTree(struct HuffmanNode *root) {
    if (root->left) {
        freeHuffmanTree(root->left);
    }
    if (root->right) {
        freeHuffmanTree(root->right);
    }
    free(root);
}

// The main function that builds a Huffman tree and prints its codes
void huffmanCoding(char *data, int n) {
    // Create an array of size 256 (i.e. 8-bit characters)
    struct HuffmanNode *nodes[256];
    for (int i = 0; i < 256; ++i) {
        nodes[i] = newNode((char)i, 0);
    }
    // Calculate the frequency of each character in the input string
    for (int i = 0; i < n; ++i) {
        ++nodes[data[i]]->frequency;
    }
    // Create a min heap of the Huffman nodes
    buildMinHeap(nodes, 256);
    // Create a Huffman tree from the min heap
    struct HuffmanNode *root = createHuffmanTree(nodes, 256);
    // Print the codes of the Huffman tree
    char code[100];
    printCodes(root, code, 0);
    // Free the Huffman tree
    freeHuffmanTree(root);
}

// Driver code
int main() {
    char data[] = "Huffman coding is a lossless data compression algorithm";
    int n = strlen(data);
    huffmanCoding(data, n);
    return 0;
}