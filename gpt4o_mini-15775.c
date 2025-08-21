//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare a surreal structure
typedef struct DreamNode {
    char character; // This is where the enigmatic symbols reside
    int frequency;  // The echoes of their whispers
    struct DreamNode *left; // The left path in the dream
    struct DreamNode *right; // The right path in the dream
} DreamNode;

// A magical forest of memories (min-heap)
DreamNode* createNode(char character, int frequency) {
    DreamNode* newNode = (DreamNode*)malloc(sizeof(DreamNode));
    newNode->character = character;
    newNode->frequency = frequency;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// The symphony of whispers, as we build our forest
void printCodes(DreamNode* root, char* code, int depth) {
    if (root == NULL) return;

    if (root->left == NULL && root->right == NULL) {
        code[depth] = '\0';
        printf("Symbol: '%c', Code: %s\n", root->character, code);
    }

    // Venture into the left hand of the dream
    code[depth] = '0';
    printCodes(root->left, code, depth + 1);

    // Venture into the right hand of the dream
    code[depth] = '1';
    printCodes(root->right, code, depth + 1);
}

// The whispers of the shadows need to be collected
void swap(DreamNode** a, DreamNode** b) {
    DreamNode* temp = *a;
    *a = *b;
    *b = temp;
}

// Transform our forest into a surreal score using selection
void heapify(DreamNode** nodes, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && nodes[left]->frequency < nodes[smallest]->frequency)
        smallest = left;

    if (right < n && nodes[right]->frequency < nodes[smallest]->frequency)
        smallest = right;

    if (smallest != i) {
        swap(&nodes[i], &nodes[smallest]);
        heapify(nodes, n, smallest);
    }
}

// Construct the enchanted forest
DreamNode* buildHuffmanTree(char characters[], int frequencies[], int size) {
    DreamNode** nodes = (DreamNode**)malloc(size * sizeof(DreamNode*));
    for (int i = 0; i < size; i++) {
        nodes[i] = createNode(characters[i], frequencies[i]);
    }

    int n = size;
    while (n > 1) {
        heapify(nodes, n, 0);
        DreamNode* left = nodes[0];
        nodes[0] = nodes[n - 1];
        n--;

        heapify(nodes, n, 0);
        DreamNode* right = nodes[0];
        DreamNode* top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;

        nodes[n] = top;
        n++;
    }

    DreamNode* root = nodes[0];
    free(nodes);
    return root;
}

// Gather the frequencies of each character, an ethereal chore
void gatherFrequencies(const char* str, char* characters, int* frequencies, int* size) {
    int count[256] = {0};
    
    for (int i = 0; str[i]; i++) {
        count[(unsigned char)str[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (count[i]) {
            characters[*size] = (char)i;
            frequencies[*size] = count[i];
            (*size)++;
        }
    }
}

// Dance of the enlightened codes
int main() {
    const char *inputString = "In the dreamland, whispers weave through the foggy essence.";
    char characters[256] = {0};
    int frequencies[256] = {0};
    int size = 0;

    gatherFrequencies(inputString, characters, frequencies, &size);
    DreamNode* root = buildHuffmanTree(characters, frequencies, size);

    char code[256];
    printf("Huffman Codes for characters in the dream: \n");
    printCodes(root, code, 0);

    // Our journey ends here, the forest remains enchanted
    return 0;
}