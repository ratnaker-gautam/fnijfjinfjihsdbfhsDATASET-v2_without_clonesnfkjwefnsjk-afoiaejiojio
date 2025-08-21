//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HEIGHT 256

struct Node {
  char character;
  int frequency;
  struct Node* left;
  struct Node* right;
};

struct Node* insertNode(struct Node* node, char character, int frequency) {
  if (node == NULL) {
    node = (struct Node*)malloc(sizeof(struct Node));
    node->character = character;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;
  } else if (character < node->character) {
    node->left = insertNode(node->left, character, frequency);
  } else {
    node->right = insertNode(node->right, character, frequency);
  }

  return node;
}

struct Node* buildHuffmanTree(char* text) {
  struct Node* root = NULL;
  int frequency[MAX_TREE_HEIGHT] = {0};

  for (int i = 0; text[i] != '\0'; i++) {
    frequency[text[i]]++;
  }

  for (int i = 0; i < MAX_TREE_HEIGHT; i++) {
    if (frequency[i] > 0) {
      insertNode(root, (char)i, frequency[i]);
    }
  }

  return root;
}

void huffmanEncode(struct Node* node, char* buffer) {
  if (node) {
    buffer[0] = '\0';
    huffmanEncode(node->left, buffer);
    huffmanEncode(node->right, buffer);

    char prefix[2] = "";
    prefix[0] = node->character;
    prefix[1] = '\0';
    strcat(buffer, prefix);
  }
}

int main() {
  char text[] = "This is a sample text for Huffman Coding.";
  char* encodedText = NULL;

  struct Node* root = buildHuffmanTree(text);
  encodedText = malloc(1024);

  huffmanEncode(root, encodedText);

  printf("%s", encodedText);

  free(encodedText);
  free(root);

  return 0;
}