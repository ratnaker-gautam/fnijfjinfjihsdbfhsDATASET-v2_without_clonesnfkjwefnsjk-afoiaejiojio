//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Sherlock Holmes
// A unique C Huffman Coding Implementation example program in a Sherlock Holmes style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in the Huffman tree
typedef struct HuffmanNode {
  int symbol;
  int weight;
  struct HuffmanNode *left;
  struct HuffmanNode *right;
} HuffmanNode;

// Structure to represent a Huffman tree
typedef struct HuffmanTree {
  HuffmanNode *root;
  int size;
} HuffmanTree;

// Function to create a new Huffman tree
HuffmanTree *createHuffmanTree(int *symbols, int *weights, int size) {
  HuffmanTree *tree = (HuffmanTree *)malloc(sizeof(HuffmanTree));
  tree->root = NULL;
  tree->size = size;

  // Create a new Huffman tree
  for (int i = 0; i < size; i++) {
    HuffmanNode *node = (HuffmanNode *)malloc(sizeof(HuffmanNode));
    node->symbol = symbols[i];
    node->weight = weights[i];
    node->left = NULL;
    node->right = NULL;

    // Add the node to the tree
    if (tree->root == NULL) {
      tree->root = node;
    } else {
      HuffmanNode *current = tree->root;
      while (current != NULL) {
        if (current->weight < node->weight) {
          if (current->right == NULL) {
            current->right = node;
            break;
          } else {
            current = current->right;
          }
        } else {
          if (current->left == NULL) {
            current->left = node;
            break;
          } else {
            current = current->left;
          }
        }
      }
    }
  }

  return tree;
}

// Function to encode a message using Huffman coding
char *encodeMessage(char *message, HuffmanTree *tree) {
  // Create an array to store the encoded message
  char *encodedMessage = (char *)malloc(strlen(message) * sizeof(char));

  // Encode the message
  HuffmanNode *current = tree->root;
  int i = 0;
  while (i < strlen(message)) {
    if (current->left != NULL && current->right != NULL) {
      if (message[i] == current->left->symbol) {
        encodedMessage[i] = '0';
        current = current->left;
      } else if (message[i] == current->right->symbol) {
        encodedMessage[i] = '1';
        current = current->right;
      } else {
        // Error: symbol not found in the tree
        return NULL;
      }
    } else {
      // Error: invalid tree
      return NULL;
    }
    i++;
  }

  return encodedMessage;
}

// Function to decode a message using Huffman coding
char *decodeMessage(char *encodedMessage, HuffmanTree *tree) {
  // Create an array to store the decoded message
  char *decodedMessage = (char *)malloc(strlen(encodedMessage) * sizeof(char));

  // Decode the message
  HuffmanNode *current = tree->root;
  int i = 0;
  while (i < strlen(encodedMessage)) {
    if (encodedMessage[i] == '0') {
      current = current->left;
    } else if (encodedMessage[i] == '1') {
      current = current->right;
    } else {
      // Error: invalid encoded message
      return NULL;
    }

    if (current->left == NULL && current->right == NULL) {
      decodedMessage[i] = current->symbol;
      current = tree->root;
    }

    i++;
  }

  return decodedMessage;
}

// Function to print the Huffman tree
void printHuffmanTree(HuffmanTree *tree) {
  printf("Huffman Tree:\n");
  printHuffmanNode(tree->root, 0);
}

// Function to print a Huffman node
void printHuffmanNode(HuffmanNode *node, int depth) {
  if (node == NULL) {
    return;
  }

  for (int i = 0; i < depth; i++) {
    printf(" ");
  }

  printf("%d (%d)\n", node->symbol, node->weight);

  printHuffmanNode(node->left, depth + 1);
  printHuffmanNode(node->right, depth + 1);
}

int main() {
  // Create a Huffman tree for the example message
  int symbols[] = { 'A', 'B', 'C', 'D', 'E' };
  int weights[] = { 1, 2, 3, 4, 5 };
  HuffmanTree *tree = createHuffmanTree(symbols, weights, 5);

  // Encode the message
  char *message = "ABBCCDE";
  char *encodedMessage = encodeMessage(message, tree);

  // Print the encoded message
  printf("Encoded message: %s\n", encodedMessage);

  // Decode the message
  char *decodedMessage = decodeMessage(encodedMessage, tree);

  // Print the decoded message
  printf("Decoded message: %s\n", decodedMessage);

  // Print the Huffman tree
  printHuffmanTree(tree);

  return 0;
}