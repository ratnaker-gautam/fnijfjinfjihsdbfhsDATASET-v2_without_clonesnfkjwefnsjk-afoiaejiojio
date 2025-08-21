//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_TREE_HEIGHT 32

typedef struct Node {
  char value;
  int frequency;
  struct Node* left;
  struct Node* right;
} Node;

void print_huffman_tree(Node* root) {
  if (root == NULL) {
    return;
  }
  print_huffman_tree(root->left);
  printf("%c (%d)\n", root->value, root->frequency);
  print_huffman_tree(root->right);
}

void build_huffman_tree(Node* root, int* freq) {
  int i, j, k;
  Node* new_node;

  for (i = 0; i < MAX_TREE_HEIGHT; i++) {
    for (j = 0; j < MAX_CHARS; j++) {
      if (freq[j] != 0) {
        new_node = malloc(sizeof(Node));
        new_node->value = j;
        new_node->frequency = freq[j];
        new_node->left = NULL;
        new_node->right = NULL;

        if (root == NULL) {
          root = new_node;
        } else {
          for (k = 0; k < MAX_TREE_HEIGHT; k++) {
            if (root->frequency > new_node->frequency) {
              new_node->left = root;
              root = new_node;
            } else {
              new_node->right = root;
              root = new_node;
            }
          }
        }
      }
    }
  }
}

void huffman_encode(Node* root, char* input, char* output) {
  int i, j;
  Node* node = root;
  char* ptr = output;

  for (i = 0; i < strlen(input); i++) {
    for (j = 0; j < MAX_TREE_HEIGHT; j++) {
      if (node->value == input[i]) {
        *ptr = j;
        ptr++;
        break;
      } else if (node->value < input[i]) {
        node = node->right;
      } else {
        node = node->left;
      }
    }
  }
}

int main() {
  Node* root = NULL;
  int freq[MAX_CHARS] = {0};
  char input[1024];
  char output[1024];

  // Build the Huffman tree
  build_huffman_tree(root, freq);

  // Print the Huffman tree
  print_huffman_tree(root);

  // Huffman encode the input string
  huffman_encode(root, input, output);

  // Print the encoded string
  printf("Encoded string: %s\n", output);

  return 0;
}