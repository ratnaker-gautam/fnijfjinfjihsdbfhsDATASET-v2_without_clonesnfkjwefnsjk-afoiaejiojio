//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: futuristic
// Transmission from the future: a futuristic Huffman Coding implementation

#include <stdio.h>
#include <stdlib.h>

// Node structure for the Huffman tree
typedef struct Node {
  unsigned char symbol;
  unsigned int frequency;
  struct Node *left, *right;
} Node;

// Comparator function for qsort() to sort nodes based on frequency
int compareNodes(const void *a, const void *b) {
  Node *nodeA = (Node *)a;
  Node *nodeB = (Node *)b;
  return (int)(nodeA->frequency - nodeB->frequency);
}

// Build the Huffman tree
Node *buildHuffmanTree(unsigned char symbols[], unsigned int frequencies[], int size) {
  // Sort the nodes in ascending order of frequency
  Node **nodes = malloc(sizeof(Node *) * size);
  for (int i = 0; i < size; i++) {
    nodes[i] = (Node *)malloc(sizeof(Node));
    nodes[i]->symbol = symbols[i];
    nodes[i]->frequency = frequencies[i];
    nodes[i]->left = NULL;
    nodes[i]->right = NULL;
  }
  qsort(nodes, size, sizeof(Node *), compareNodes);

  // While there are more than one node in the list, merge the two nodes with the lowest frequencies
  while (size > 1) {
    Node *leftNode = nodes[0];
    Node *rightNode = nodes[1];
    nodes[0] = (Node *)malloc(sizeof(Node));
    nodes[0]->frequency = leftNode->frequency + rightNode->frequency;
    nodes[0]->left = leftNode;
    nodes[0]->right = rightNode;

    // Remove the merged nodes from the list and re-sort
    nodes = nodes + 2;
    size--;
    qsort(nodes, size, sizeof(Node *), compareNodes);
  }

  // Return the root of the Huffman tree
  return nodes[0];
}

// Generate the code table for each symbol
void generateCodeTable(Node *root, unsigned char codeTable[][8], int codeLength[]) {
  // Helper function to recursively traverse the Huffman tree and assign codewords
  void traverse(Node *node, unsigned char code[], int length) {
    if (node->left == NULL && node->right == NULL) {
      // Leaf node: assign codeword to the code table
      for (int i = 0; i < 8; i++) {
        codeTable[node->symbol][i] = code[i];
      }
      codeLength[node->symbol] = length;
    } else {
      // Internal node: traverse left and right subtrees
      code[length] = 0;
      traverse(node->left, code, length + 1);
      code[length] = 1;
      traverse(node->right, code, length + 1);
    }
  }

  // Traverse the tree and generate the code table
  unsigned char code[8];
  traverse(root, code, 0);
}

// Compress the message using the Huffman code
unsigned char *compress(unsigned char message[], int messageLength, unsigned char codeTable[][8], int codeLength[]) {
  // Calculate the total number of bits required for the compressed message
  int compressedLength = 0;
  for (int i = 0; i < messageLength; i++) {
    compressedLength += codeLength[message[i]];
  }

  // Create the compressed message buffer
  unsigned char *compressedMessage = malloc(compressedLength / 8 + 1);

  // Write the compressed message to the buffer, bit by bit
  int bitIndex = 0;
  int byteIndex = 0;
  for (int i = 0; i < messageLength; i++) {
    unsigned char code = codeTable[message[i]];
    for (int j = 0; j < codeLength[message[i]]; j++) {
      compressedMessage[byteIndex] |= code & (1 << (7 - bitIndex));
      bitIndex++;
      byteIndex += (bitIndex == 8);
      bitIndex %= 8;
    }
  }

  // Return the compressed message
  return compressedMessage;
}

// Decompress the message using the Huffman code
unsigned char *decompress(unsigned char compressedMessage[], int compressedLength, Node *root) {
  // Create the decompressed message buffer
  unsigned char *decompressedMessage = malloc(compressedLength * 8);

  // Traverse the compressed message and decode it
  int bitIndex = 0;
  int byteIndex = 0;
  Node *currentNode = root;
  for (int i = 0; i < compressedLength; i++) {
    unsigned char byte = compressedMessage[i];
    for (int j = 0; j < 8; j++) {
      currentNode = (byte & (1 << (7 - bitIndex))) ? currentNode->right : currentNode->left;
      if (currentNode->left == NULL && currentNode->right == NULL) {
        // Leaf node: append symbol to the decompressed message
        decompressedMessage[byteIndex++] = currentNode->symbol;
        currentNode = root;
      }
      bitIndex++;
      byteIndex += (bitIndex == 8);
      bitIndex %= 8;
    }
  }

  // Return the decompressed message
  return decompressedMessage;
}

// Main function
int main() {
  // Example message and frequencies
  unsigned char message[] = "The quick brown fox jumps over the lazy dog";
  unsigned int frequencies[256] = {0};
  for (int i = 0; i < sizeof(message); i++) {
    frequencies[(int)message[i]]++;
  }

  // Build the Huffman tree
  Node *root = buildHuffmanTree(NULL, frequencies, 256);

  // Generate the code table
  unsigned char codeTable[256][8];
  int codeLength[256];
  generateCodeTable(root, codeTable, codeLength);

  // Compress the message
  int compressedLength = (sizeof(message) * 8 + 7) / 8;
  unsigned char *compressedMessage = compress(message, sizeof(message), codeTable, codeLength);

  // Decompress the message
  unsigned char *decompressedMessage = decompress(compressedMessage, compressedLength, root);

  // Print the original, compressed, and decompressed messages
  printf("Original Message: %s\n", message);
  printf("Compressed Message: ");
  for (int i = 0; i < compressedLength; i++) {
    printf("%02X", compressedMessage[i]);
  }
  printf("\n");
  printf("Decompressed Message: %s\n", decompressedMessage);

  // Free the allocated memory
  free(root);
  free(compressedMessage);
  free(decompressedMessage);

  return 0;
}