//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in a Huffman tree
typedef struct node {
  char data;
  int frequency;
  struct node *left;
  struct node *right;
} Node;

// A Huffman tree
typedef struct tree {
  Node *root;
} Tree;

// Create a new node
Node *createNode(char data, int frequency) {
  Node *node = (Node *)malloc(sizeof(Node));
  node->data = data;
  node->frequency = frequency;
  node->left = NULL;
  node->right = NULL;
  return node;
}

// Create a new tree
Tree *createTree() {
  Tree *tree = (Tree *)malloc(sizeof(Tree));
  tree->root = NULL;
  return tree;
}

// Insert a node into a tree
void insertNode(Tree *tree, Node *node) {
  if (tree->root == NULL) {
    tree->root = node;
  } else {
    Node *current = tree->root;
    while (1) {
      if (node->frequency < current->frequency) {
        if (current->left == NULL) {
          current->left = node;
          break;
        } else {
          current = current->left;
        }
      } else {
        if (current->right == NULL) {
          current->right = node;
          break;
        } else {
          current = current->right;
        }
      }
    }
  }
}

// Build a Huffman tree from a frequency table
Tree *buildTree(char *data, int *frequency, int size) {
  Tree *tree = createTree();
  for (int i = 0; i < size; i++) {
    insertNode(tree, createNode(data[i], frequency[i]));
  }
  return tree;
}

// Print the Huffman codes for the characters in a tree
void printCodes(Tree *tree, char *code, int top) {
  if (tree->root == NULL) {
    return;
  } else if (tree->root->left == NULL && tree->root->right == NULL) {
    printf("%c: %s\n", tree->root->data, code);
  } else {
    char leftCode[top + 1];
    char rightCode[top + 1];
    strcpy(leftCode, code);
    strcpy(rightCode, code);
    leftCode[top] = '0';
    rightCode[top] = '1';
    printCodes(tree->root->left, leftCode, top + 1);
    printCodes(tree->root->right, rightCode, top + 1);
  }
}

// Encode a string using a Huffman tree
char *encode(Tree *tree, char *data) {
  int size = strlen(data);
  char *encodedData = (char *)malloc(size * 8);
  int top = 0;
  for (int i = 0; i < size; i++) {
    Node *current = tree->root;
    while (current->left != NULL || current->right != NULL) {
      if (data[i] == current->data) {
        break;
      } else if (data[i] < current->data) {
        current = current->left;
        encodedData[top++] = '0';
      } else {
        current = current->right;
        encodedData[top++] = '1';
      }
    }
    encodedData[top++] = '1';
  }
  encodedData[top] = '\0';
  return encodedData;
}

// Decode a string using a Huffman tree
char *decode(Tree *tree, char *encodedData) {
  int size = strlen(encodedData);
  char *decodedData = (char *)malloc(size);
  int top = 0;
  Node *current = tree->root;
  for (int i = 0; i < size; i++) {
    if (encodedData[i] == '0') {
      current = current->left;
    } else if (encodedData[i] == '1') {
      current = current->right;
    }
    if (current->left == NULL && current->right == NULL) {
      decodedData[top++] = current->data;
      current = tree->root;
    }
  }
  decodedData[top] = '\0';
  return decodedData;
}

int main() {
  char data[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int frequency[] = {8, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};
  int size = strlen(data);
  Tree *tree = buildTree(data, frequency, size);
  char code[100];
  printCodes(tree, code, 0);
  char *encodedData = encode(tree, data);
  printf("Encoded data: %s\n", encodedData);
  char *decodedData = decode(tree, encodedData);
  printf("Decoded data: %s\n", decodedData);
  return 0;
}