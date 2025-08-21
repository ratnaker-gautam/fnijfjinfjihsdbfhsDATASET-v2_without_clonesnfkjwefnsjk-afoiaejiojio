//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_SIZE 1024

typedef struct Node {
  struct Node* left;
  struct Node* right;
  char symbol;
  int frequency;
} Node;

Node* insertNode(Node* node, char symbol, int frequency) {
  if (node == NULL) {
    node = malloc(sizeof(Node));
    node->left = NULL;
    node->right = NULL;
    node->symbol = symbol;
    node->frequency = frequency;
  } else if (frequency < node->frequency) {
    node->left = insertNode(node->left, symbol, frequency);
  } else {
    node->right = insertNode(node->right, symbol, frequency);
  }

  return node;
}

void huffmanEncode(Node* node, char* encoded) {
  if (node) {
    encoded[0] = '\0';
    huffmanEncode(node->left, encoded);
    huffmanEncode(node->right, encoded);

    char leftStr[MAX_TREE_SIZE], rightStr[MAX_TREE_SIZE];
    sprintf(leftStr, "%s0", node->symbol);
    sprintf(rightStr, "%s1", node->symbol);

    int leftLen = strlen(leftStr);
    int rightLen = strlen(rightStr);

    int minLen = (leftLen < rightLen) ? leftLen : rightLen;

    for (int i = 0; i < minLen; i++) {
      encoded[i] = leftStr[i] == rightStr[i] ? '0' : '1';
    }

    strcat(encoded, rightStr);
  }
}

int main() {
  char text[] = "This is a sample text for Huffman coding.";
  int textLen = strlen(text);

  Node* root = insertNode(NULL, text[0], 1);
  for (int i = 1; i < textLen; i++) {
    insertNode(root, text[i], 1);
  }

  char encoded[MAX_TREE_SIZE];
  huffmanEncode(root, encoded);

  printf("%s", encoded);

  return 0;
}