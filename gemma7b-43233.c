//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 256

typedef struct Node {
  struct Node* left;
  struct Node* right;
  int symbol;
  int frequency;
} Node;

void insert(Node* node, int symbol, int frequency) {
  if (node == NULL) {
    node = malloc(sizeof(Node));
    node->left = NULL;
    node->right = NULL;
    node->symbol = symbol;
    node->frequency = frequency;
  } else if (symbol < node->symbol) {
    insert(node->left, symbol, frequency);
  } else {
    insert(node->right, symbol, frequency);
  }
}

void huffman_encode(Node* node, char* buffer, int index) {
  if (node) {
    huffman_encode(node->left, buffer, index);
    huffman_encode(node->right, buffer, index);

    buffer[index++] = node->symbol;
    buffer[index++] = node->frequency;
  }
}

int main() {
  char text[] = "This is a sample text for Huffman coding.";
  int text_length = strlen(text);

  Node* root = NULL;
  for (int i = 0; i < text_length; i++) {
    insert(root, text[i], 1);
  }

  char* encoded_text = malloc(text_length * 2);
  huffman_encode(root, encoded_text, 0);

  printf("Encoded text: %s\n", encoded_text);

  free(encoded_text);
  free(root);

  return 0;
}