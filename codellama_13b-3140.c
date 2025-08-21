//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: safe
// Huffman coding implementation example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Huffman tree node
typedef struct node {
  int frequency;
  struct node *left;
  struct node *right;
  char *symbol;
} node;

// Create a new node with the given frequency and symbol
node *new_node(int frequency, char *symbol) {
  node *n = malloc(sizeof(node));
  n->frequency = frequency;
  n->symbol = symbol;
  n->left = NULL;
  n->right = NULL;
  return n;
}

// Insert a new node into the tree
void insert_node(node **root, node *new_node) {
  // If the tree is empty, create a new node with the given frequency and symbol
  if (*root == NULL) {
    *root = new_node;
  } else {
    // If the new node has a lower frequency than the current node, insert it to the left
    if (new_node->frequency < (*root)->frequency) {
      if ((*root)->left == NULL) {
        (*root)->left = new_node;
      } else {
        insert_node(&(*root)->left, new_node);
      }
    // If the new node has a higher frequency than the current node, insert it to the right
    } else {
      if ((*root)->right == NULL) {
        (*root)->right = new_node;
      } else {
        insert_node(&(*root)->right, new_node);
      }
    }
  }
}

// Print the Huffman tree
void print_tree(node *root) {
  if (root == NULL) {
    return;
  }
  printf("%s (%d)\n", root->symbol, root->frequency);
  print_tree(root->left);
  print_tree(root->right);
}

// Encode the input string using Huffman coding
void encode_string(node *root, char *input) {
  // Initialize the encoded string as an empty string
  char *encoded = "";
  // Iterate over the input string
  for (int i = 0; i < strlen(input); i++) {
    // Find the corresponding node in the Huffman tree
    node *current = root;
    while (current != NULL) {
      // If the current node has a left child, move to the left child
      if (current->left != NULL && current->left->symbol == input[i]) {
        current = current->left;
      // If the current node has a right child, move to the right child
      } else if (current->right != NULL && current->right->symbol == input[i]) {
        current = current->right;
      // If the current node has no children, we have found the correct node
      } else {
        break;
      }
    }
    // If the current node is a leaf node, append its symbol to the encoded string
    if (current->left == NULL && current->right == NULL) {
      encoded = strcat(encoded, current->symbol);
    }
  }
  // Print the encoded string
  printf("Encoded string: %s\n", encoded);
}

// Decode the input string using Huffman coding
void decode_string(node *root, char *encoded) {
  // Initialize the decoded string as an empty string
  char *decoded = "";
  // Iterate over the encoded string
  for (int i = 0; i < strlen(encoded); i++) {
    // Find the corresponding node in the Huffman tree
    node *current = root;
    while (current != NULL) {
      // If the current node has a left child, move to the left child
      if (current->left != NULL && current->left->symbol == encoded[i]) {
        current = current->left;
      // If the current node has a right child, move to the right child
      } else if (current->right != NULL && current->right->symbol == encoded[i]) {
        current = current->right;
      // If the current node has no children, we have found the correct node
      } else {
        break;
      }
    }
    // If the current node is a leaf node, append its symbol to the decoded string
    if (current->left == NULL && current->right == NULL) {
      decoded = strcat(decoded, current->symbol);
    }
  }
  // Print the decoded string
  printf("Decoded string: %s\n", decoded);
}

int main() {
  // Create a new Huffman tree
  node *root = NULL;
  // Insert the nodes into the tree
  insert_node(&root, new_node(5, "a"));
  insert_node(&root, new_node(9, "b"));
  insert_node(&root, new_node(12, "c"));
  insert_node(&root, new_node(13, "d"));
  insert_node(&root, new_node(16, "e"));
  // Print the Huffman tree
  print_tree(root);
  // Encode the input string
  encode_string(root, "hello");
  // Decode the encoded string
  decode_string(root, "101010101011");
  return 0;
}