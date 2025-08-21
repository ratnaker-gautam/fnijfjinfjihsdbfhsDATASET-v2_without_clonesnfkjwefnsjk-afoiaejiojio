//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_DEPTH 128

typedef struct Node {
  struct Node* left;
  struct Node* right;
  char character;
  int frequency;
} Node;

Node* insertNode(Node* node, char character, int frequency) {
  if (node == NULL) {
    node = malloc(sizeof(Node));
    node->left = NULL;
    node->right = NULL;
    node->character = character;
    node->frequency = frequency;
  } else if (character < node->character) {
    node->left = insertNode(node->left, character, frequency);
  } else {
    node->right = insertNode(node->right, character, frequency);
  }

  return node;
}

void huffmanEncode(Node* node, char* buffer, int index) {
  if (node != NULL) {
    buffer[index] = node->character;
    index++;

    huffmanEncode(node->left, buffer, index);
    huffmanEncode(node->right, buffer, index);
  }
}

int main() {
  char text[] = "This is a sample text for Huffman Coding.";
  int textLength = strlen(text);

  Node* root = insertNode(NULL, text[0], 1);
  for (int i = 1; i < textLength; i++) {
    insertNode(root, text[i], 1);
  }

  char* encodedText = malloc(textLength * 2);
  int encodedTextIndex = 0;

  huffmanEncode(root, encodedText, encodedTextIndex);

  printf("Encoded text:\n");
  printf("%s\n", encodedText);

  free(encodedText);
  free(root);

  return 0;
}