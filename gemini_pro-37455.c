//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Char and its frequency
typedef struct CharFreq {
  char ch;
  int freq;
} CharFreq;

// Node of the Huffman tree
typedef struct Node {
  char ch;
  int freq;
  struct Node *left;
  struct Node *right;
} Node;

// Comparison function for qsort
int compareCharFreq(const void *a, const void *b) {
  return ((CharFreq *)a)->freq - ((CharFreq *)b)->freq;
}

// Create a new node
Node *newNode(char ch, int freq) {
  Node *node = (Node *)malloc(sizeof(Node));
  node->ch = ch;
  node->freq = freq;
  node->left = NULL;
  node->right = NULL;
  return node;
}

// Build the Huffman tree
Node *buildHuffmanTree(CharFreq *charFreq, int size) {
  // Sort the charFreq array in ascending order of frequency
  qsort(charFreq, size, sizeof(CharFreq), compareCharFreq);

  // Create a min heap of size 2 * size - 1
  Node **heap = (Node **)malloc((2 * size - 1) * sizeof(Node *));
  int heapSize = 0;

  // Insert all nodes into the heap
  for (int i = 0; i < size; i++) {
    heap[heapSize++] = newNode(charFreq[i].ch, charFreq[i].freq);
  }

  // Build the Huffman tree
  while (heapSize > 1) {
    // Extract the two nodes with the lowest frequencies
    Node *left = heap[0];
    heap[0] = heap[heapSize - 1];
    heapSize--;
    Node *right = heap[0];
    heap[0] = heap[heapSize - 1];
    heapSize--;

    // Create a new node with a frequency equal to the sum of the frequencies of the two extracted nodes
    Node *parent = newNode('\0', left->freq + right->freq);
    parent->left = left;
    parent->right = right;

    // Insert the new node into the heap
    heap[heapSize++] = parent;

    // Reheapify the heap
    int i = heapSize - 1;
    while (i > 0 && heap[i]->freq < heap[(i - 1) / 2]->freq) {
      Node *temp = heap[i];
      heap[i] = heap[(i - 1) / 2];
      heap[(i - 1) / 2] = temp;
      i = (i - 1) / 2;
    }
  }

  // Return the root of the Huffman tree
  return heap[0];
}

// Print the Huffman codes for each character
void printHuffmanCodes(Node *root, char *code, int codeLen) 
{
    if (root->left == NULL && root->right == NULL) 
    {
        printf("%c: %s\n", root->ch, code);
        return;
    }

    code[codeLen] = '0';
    printHuffmanCodes(root->left, code, codeLen + 1);
    code[codeLen] = '1';
    printHuffmanCodes(root->right, code, codeLen + 1);
}

// Free the Huffman tree
void freeHuffmanTree(Node *root) {
  if (root == NULL) {
    return;
  }

  freeHuffmanTree(root->left);
  freeHuffmanTree(root->right);
  free(root);
}

// Encode the input string using the Huffman codes
char *encode(char *input, Node *root) {
  int inputLen = strlen(input);
  char *encoded = (char *)malloc((inputLen + 1) * sizeof(char));
  int encodedLen = 0;

  for (int i = 0; i < inputLen; i++) {
    Node *node = root;

    while (node->left != NULL && node->right != NULL) {
      if (input[i] == node->ch) {
        break;
      } else if (input[i] < node->ch) {
        node = node->left;
      } else {
        node = node->right;
      }
    }

    encoded[encodedLen++] = node->ch;
  }

  encoded[encodedLen] = '\0';
  return encoded;
}

// Decode the input string using the Huffman codes
char *decode(char *input, Node *root) {
  int inputLen = strlen(input);
  char *decoded = (char *)malloc((inputLen + 1) * sizeof(char));
  int decodedLen = 0;

  Node *node = root;

  for (int i = 0; i < inputLen; i++) {
    if (input[i] == '0') {
      node = node->left;
    } else if (input[i] == '1') {
      node = node->right;
    }

    if (node->left == NULL && node->right == NULL) {
      decoded[decodedLen++] = node->ch;
      node = root;
    }
  }

  decoded[decodedLen] = '\0';
  return decoded;
}

int main() {
  // Input string
  char *input = "inputstring";

 
  // character and frequency
  int charFreqCount = 0;
  CharFreq *charFreq = (CharFreq *)malloc(strlen(input) * sizeof(CharFreq));

  // Calculate the frequency of each character in the input string
  for (int i = 0; i < strlen(input); i++) {
    int found = 0;
    for (int j = 0; j < charFreqCount; j++) {
      if (charFreq[j].ch == input[i]) {
        charFreq[j].freq++;
        found = 1;
        break;
      }
    }
    if (!found) {
      charFreq[charFreqCount].ch = input[i];
      charFreq[charFreqCount].freq = 1;
      charFreqCount++;
    }
  }

  // Build the Huffman tree
  Node *root = buildHuffmanTree(charFreq, charFreqCount);

  // Print the Huffman codes for each character
  char code[100];
  printf("Huffman Codes for each character:\n");
  printHuffmanCodes(root, code, 0);

  // Encode the input string
  char *encoded = encode(input, root);
  printf("\nEncoded text: %s\n", encoded);

  // Decode the encoded text
  char *decoded = decode(encoded, root);
  printf("\nDecoded text: %s\n", decoded);

  // Free the Huffman tree
  freeHuffmanTree(root);

  return 0;
}