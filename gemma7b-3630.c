//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_SIZE 1024

typedef struct Node {
  char character;
  int frequency;
  struct Node* left;
  struct Node* right;
} Node;

struct Node* insertNode(struct Node* node, char character, int frequency) {
  if (node == NULL) {
    node = malloc(sizeof(struct Node));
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

void huffmanCode(struct Node* node) {
  char prefix[MAX_TREE_SIZE];
  prefix[0] = '\0';

  traverse(node, prefix);

  printf("Huffman code: \n");
  printf("%s\n", prefix);
}

void traverse(struct Node* node, char* prefix) {
  prefix[node->frequency] = node->character;
  if (node->left) {
    traverse(node->left, prefix);
  }
  if (node->right) {
    traverse(node->right, prefix);
  }
}

int main() {
  struct Node* root = insertNode(NULL, 'a', 5);
  insertNode(root, 'b', 3);
  insertNode(root, 'c', 2);
  insertNode(root, 'd', 4);
  insertNode(root, 'e', 6);

  huffmanCode(root);

  return 0;
}