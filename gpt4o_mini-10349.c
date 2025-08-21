//GPT-4o-mini DATASET v1.0 Category: Huffman Coding Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

// Node structure for the Huffman tree
struct Node {
    char character;
    unsigned frequency;
    struct Node *left, *right;
};

// Priority queue functions
struct Node* createNode(char character, unsigned frequency) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->character = character;
    temp->frequency = frequency;
    temp->left = temp->right = NULL;
    return temp;
}

// Function to build the Huffman tree
struct Node* buildHuffmanTree(char characters[], int frequencies[], int size) {
    struct Node* left;
    struct Node* right;
    struct Node* top;

    // Use a simple array sort for demonstration purposes
    while (size != 1) {
        // Sort by frequency
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (frequencies[j] > frequencies[j + 1]) {
                    // Swap frequencies
                    int tempFreq = frequencies[j];
                    frequencies[j] = frequencies[j + 1];
                    frequencies[j + 1] = tempFreq;

                    // Swap characters
                    char tempChar = characters[j];
                    characters[j] = characters[j + 1];
                    characters[j + 1] = tempChar;
                }
            }
        }

        left = createNode(characters[0], frequencies[0]);
        right = createNode(characters[1], frequencies[1]);

        // Merge the two lowest frequency nodes
        top = createNode('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;

        // Replace the two smallest frequencies with the new node
        characters[0] = top->character;
        frequencies[0] = top->frequency;
        for (int i = 1; i < size - 1; i++) {
            characters[i] = characters[i + 1];
            frequencies[i] = frequencies[i + 1];
        }
        size--;
    }

    return top; // Root node of Huffman Tree
}

// Function to print Huffman codes
void printCodes(struct Node* root, char* code, int top) {
    // If left child is not null, traverse left
    if (root->left) {
        code[top] = '0';
        printCodes(root->left, code, top + 1);
    }

    // If right child is not null, traverse right
    if (root->right) {
        code[top] = '1';
        printCodes(root->right, code, top + 1);
    }

    // If this node is a leaf node
    if (!(root->left) && !(root->right)) {
        printf("%c: ", root->character);
        for (int i = 0; i < top; i++)
            printf("%c", code[i]);
        printf("\n");
    }
}

// Function to encode the message using Huffman codes
void encodeMessage(struct Node* root, char* message) {
    char code[MAX_CHAR];
    int i, index = 0;
    
    for (i = 0; message[i] != '\0'; i++) {
        struct Node* current = root;

        // Traverse the tree to find the character's code
        while (current->left || current->right) {
            if (current->left && strchr(code, message[i]) != NULL) {
                code[index++] = '0';
                current = current->left;
            } else if (current->right && strchr(code, message[i]) != NULL) {
                code[index++] = '1';
                current = current->right;
            }
        }

        code[index] = '\0';
        printf("Encoded '%c': %s\n", message[i], code);
        index = 0; // Reset index for next character
    }
}

// Function to free the Huffman tree
void freeHuffmanTree(struct Node* root) {
    if (root) {
        freeHuffmanTree(root->left);
        freeHuffmanTree(root->right);
        free(root);
    }
}

int main() {
    char characters[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int frequencies[] = {5, 9, 12, 13, 16, 45};
    int size = sizeof(frequencies) / sizeof(frequencies[0]);
    
    struct Node* root = buildHuffmanTree(characters, frequencies, size);
    
    char code[MAX_CHAR];
    printf("Huffman Codes:\n");
    printCodes(root, code, 0);
    
    char message[] = "abcde";
    printf("\nEncoding Message:\n");
    encodeMessage(root, message);
    
    freeHuffmanTree(root);
    return 0;
}