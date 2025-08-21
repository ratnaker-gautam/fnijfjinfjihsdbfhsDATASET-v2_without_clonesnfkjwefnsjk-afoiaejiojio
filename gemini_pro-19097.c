//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for Huffman Tree
typedef struct node {
  int freq;
  char data;
  struct node *left;
  struct node *right;
} node_t;

// Comparison function for qsort()
int compare(const void *a, const void *b) {
  node_t *n1 = (node_t *)a;
  node_t *n2 = (node_t *)b;
  return (n1->freq - n2->freq);
}

// Build Huffman Tree
node_t *build_tree(char *str, int len) {
  int i;

  // Initialize frequency table
  int freq[256] = {0};
  for (i = 0; i < len; i++) {
    freq[str[i]]++;
  }

  // Create a priority queue
  int total_nodes = 0;
  for (i = 0; i < 256; i++) {
    if (freq[i] > 0) {
      total_nodes++;
    }
  }

  node_t *nodes[total_nodes];
  int num_nodes = 0;
  for (i = 0; i < 256; i++) {
    if (freq[i] > 0) {
      node_t *node = malloc(sizeof(node_t));
      node->freq = freq[i];
      node->data = i;
      node->left = NULL;
      node->right = NULL;
      nodes[num_nodes++] = node;
    }
  }

  // Sort the priority queue
  qsort(nodes, num_nodes, sizeof(node_t *), compare);

  // Build Huffman Tree
  while (num_nodes > 1) {
    node_t *n1 = nodes[0];
    node_t *n2 = nodes[1];
    node_t *new_node = malloc(sizeof(node_t));
    new_node->freq = n1->freq + n2->freq;
    new_node->data = 0;  // Internal node
    new_node->left = n1;
    new_node->right = n2;
    nodes[0] = new_node;
    nodes[1] = nodes[num_nodes - 1];
    num_nodes--;
    qsort(nodes, num_nodes, sizeof(node_t *), compare);
  }

  return nodes[0];
}

// Generate Huffman Codes
void generate_codes(node_t *root, char *codes[], char *code, int len) {
  if (root->left == NULL && root->right == NULL) {
    codes[root->data] = strdup(code);
    return;
  }
  char new_code[len + 1];
  strcpy(new_code, code);
  new_code[len] = '0';
  generate_codes(root->left, codes, new_code, len + 1);
  new_code[len] = '1';
  generate_codes(root->right, codes, new_code, len + 1);
}

// Encode a string using Huffman Codes
char *encode(char *str, int len, char *codes[]) {
  int i;
  int code_len = 0;
  for (i = 0; i < len; i++) {
    code_len += strlen(codes[str[i]]);
  }

  char *encoded_str = malloc(code_len + 1);
  int j = 0;
  for (i = 0; i < len; i++) {
    strcat(encoded_str, codes[str[i]]);
    j += strlen(codes[str[i]]);
  }

  encoded_str[code_len] = '\0';
  return encoded_str;
}

// Decode a string using Huffman Codes
char *decode(char *encoded_str, int len, node_t *root) {
  node_t *current = root;
  int i;
  char *decoded_str = malloc(len + 1);
  int j = 0;
  for (i = 0; i < len; i++) {
    if (encoded_str[i] == '0') {
      current = current->left;
    } else {
      current = current->right;
    }

    if (current->left == NULL && current->right == NULL) {
      decoded_str[j++] = current->data;
      current = root;
    }
  }

  decoded_str[j] = '\0';
  return decoded_str;
}

// Print Huffman Codes
void print_codes(char *codes[], int len) {
  int i;
  for (i = 0; i < len; i++) {
    if (codes[i] != NULL) {
      printf("%c: %s\n", i, codes[i]);
    }
  }
}

// Free Huffman Tree
void free_tree(node_t *root) {
  if (root->left != NULL) {
    free_tree(root->left);
  }
  if (root->right != NULL) {
    free_tree(root->right);
  }
  free(root);
}

int main() {
  char *str = "Huffman Coding is a lossless data compression algorithm.";
  int len = strlen(str);

  // Build Huffman Tree
  node_t *root = build_tree(str, len);

  // Generate Huffman Codes
  char *codes[256];
  for (int i = 0; i < 256; i++) {
    codes[i] = NULL;
  }
  char code[100];
  generate_codes(root, codes, code, 0);

  // Print Huffman Codes
  printf("Huffman Codes:\n");
  print_codes(codes, 256);

  // Encode the string
  char *encoded_str = encode(str, len, codes);
  printf("Encoded String: %s\n", encoded_str);

  // Decode the string
  char *decoded_str = decode(encoded_str, strlen(encoded_str), root);
  printf("Decoded String: %s\n", decoded_str);

  // Free Huffman Tree
  free_tree(root);

  return 0;
}