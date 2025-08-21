//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: recursive
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 256
#define MAX_CODE_LENGTH 16

typedef struct node {
  uint8_t symbol;
  int count;
  struct node *left;
  struct node *right;
} node_t;

typedef struct code {
  uint8_t length;
  uint8_t bits[MAX_CODE_LENGTH];
} code_t;

node_t *create_node(uint8_t symbol, int count) {
  node_t *node = malloc(sizeof(node_t));
  node->symbol = symbol;
  node->count = count;
  node->left = NULL;
  node->right = NULL;
  return node;
}

void free_node(node_t *node) {
  if (node->left != NULL) free_node(node->left);
  if (node->right != NULL) free_node(node->right);
  free(node);
}

void build_tree(node_t **root, uint8_t *symbols, int *counts, int start, int end) {
  if (start == end) {
    *root = create_node(symbols[start], counts[start]);
    return;
  }

  int min_index = start;
  int min_count = counts[start];
  for (int i = start + 1; i <= end; i++) {
    if (counts[i] < min_count) {
      min_index = i;
      min_count = counts[i];
    }
  }

  *root = create_node(symbols[min_index], counts[min_index]);
  build_tree(&(*root)->left, symbols, counts, start, min_index - 1);
  build_tree(&(*root)->right, symbols, counts, min_index + 1, end);
}

void build_codes(node_t *root, code_t *codes, uint8_t *code, int length) {
  if (root->left == NULL && root->right == NULL) {
    codes[root->symbol].length = length;
    memcpy(codes[root->symbol].bits, code, length);
    return;
  }

  code[length] = 0;
  build_codes(root->left, codes, code, length + 1);
  code[length] = 1;
  build_codes(root->right, codes, code, length + 1);
}

void compress(uint8_t *input, int input_length, uint8_t **output, int *output_length) {
  int counts[MAX_SYMBOLS] = {0};
  for (int i = 0; i < input_length; i++) {
    counts[input[i]]++;
  }

  node_t *root = NULL;
  build_tree(&root, input, counts, 0, MAX_SYMBOLS - 1);

  code_t codes[MAX_SYMBOLS];
  uint8_t code[MAX_CODE_LENGTH] = {0};
  build_codes(root, codes, code, 0);

  int output_size = 0;
  for (int i = 0; i < input_length; i++) {
    output_size += codes[input[i]].length;
  }

  *output = malloc(output_size / 8 + 1);
  memset(*output, 0, output_size / 8 + 1);

  int output_index = 0;
  int bit_index = 0;
  for (int i = 0; i < input_length; i++) {
    code_t code = codes[input[i]];
    for (int j = 0; j < code.length; j++) {
      if (code.bits[j] == 0) {
        (*output)[output_index] &= ~(1 << (7 - bit_index));
      } else {
        (*output)[output_index] |= 1 << (7 - bit_index);
      }
      bit_index++;
      if (bit_index == 8) {
        bit_index = 0;
        output_index++;
      }
    }
  }

  *output_length = output_size / 8 + (bit_index != 0);
  free_node(root);
}

int main() {
  uint8_t input[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Phasellus ac lectus lectus. Sed euismod risus nisl, at sollicitudin arcu sagittis vel. Curabitur vitae porttitor ipsum. Fusce eu posuere leo. Quisque rhoncus nisi ante, nec pharetra massa volutpat in. Aenean sollicitudin nibh vitae orci tristique, eget ultricies nisi porta.";
  int input_length = strlen((char *) input);

  uint8_t *output = NULL;
  int output_length = 0;
  compress(input, input_length, &output, &output_length);

  printf("Input: %s\n", input);
  printf("Output: ");
  for (int i = 0; i < output_length; i++) {
    printf("%02x", output[i]);
  }
  printf("\n");

  free(output);
  return 0;
}