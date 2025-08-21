//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_CODE_LENGTH 8

struct CodeNode {
  char symbol;
  int frequency;
  struct CodeNode *left;
  struct CodeNode *right;
};

void generate_codes(struct CodeNode *root, char *code, int length) {
  if (root->left == NULL && root->right == NULL) {
    printf("%c %s %d\n", root->symbol, code, length);
    return;
  }

  generate_codes(root->left, code, length + 1);
  generate_codes(root->right, code, length + 1);
}

int main(int argc, char *argv[]) {
  int i, j, k;
  int frequency[256];
  char input[BUFFER_SIZE];
  struct CodeNode *root = NULL;
  struct CodeNode *node = NULL;

  memset(frequency, 0, sizeof(frequency));

  for (i = 0; i < BUFFER_SIZE; i++) {
    input[i] = ' ';
  }

  printf("Enter the input string: ");
  fgets(input, BUFFER_SIZE, stdin);

  for (i = 0; i < strlen(input); i++) {
    frequency[input[i]]++;
  }

  for (i = 0; i < 256; i++) {
    if (frequency[i] > 0) {
      node = malloc(sizeof(struct CodeNode));
      node->symbol = i;
      node->frequency = frequency[i];
      node->left = NULL;
      node->right = NULL;

      if (root == NULL) {
        root = node;
      } else {
        struct CodeNode *current = root;
        struct CodeNode *parent = NULL;

        while (current != NULL) {
          parent = current;
          if (node->frequency > current->frequency) {
            current = current->right;
          } else {
            current = current->left;
          }
        }

        if (node->frequency > parent->frequency) {
          parent->right = node;
        } else {
          parent->left = node;
        }
      }
    }
  }

  generate_codes(root, "", 0);

  return 0;
}