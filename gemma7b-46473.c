//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_ Nodes 1024

typedef struct Node {
  struct Node* left;
  struct Node* right;
  char symbol;
  int frequency;
} Node;

void huffman_encode(Node* root, char symbol) {
  if (root == NULL) {
    root = malloc(sizeof(Node));
    root->left = NULL;
    root->right = NULL;
    root->symbol = symbol;
    root->frequency = 1;
  } else if (symbol == root->symbol) {
    root->frequency++;
  } else if (symbol < root->symbol) {
    huffman_encode(root->left, symbol);
  } else {
    huffman_encode(root->right, symbol);
  }
}

void huffman_decode(Node* root, char symbol) {
  if (root == NULL) {
    return;
  } else if (symbol == root->symbol) {
    printf("%c", root->symbol);
  } else if (symbol < root->symbol) {
    huffman_decode(root->left, symbol);
  } else {
    huffman_decode(root->right, symbol);
  }
}

int main() {
  char text[] = "This is a sample text for huffman coding.";
  int text_length = strlen(text);

  Node* root = NULL;

  for (int i = 0; i < text_length; i++) {
    huffman_encode(root, text[i]);
  }

  printf("\nEncoded text:");

  for (int i = 0; i < text_length; i++) {
    huffman_decode(root, text[i]);
  }

  return 0;
}