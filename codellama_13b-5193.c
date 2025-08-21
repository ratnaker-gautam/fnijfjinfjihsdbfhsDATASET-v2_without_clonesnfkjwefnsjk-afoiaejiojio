//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: unmistakable
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  struct node {
    int frequency;
    char value;
    struct node *left;
    struct node *right;
  };

  struct node *new_node(int freq, char val) {
    struct node *n = malloc(sizeof(struct node));
    n->frequency = freq;
    n->value = val;
    n->left = NULL;
    n->right = NULL;
    return n;
  }

  void insert(struct node **root, int freq, char val) {
    if (*root == NULL) {
      *root = new_node(freq, val);
      return;
    }

    struct node *n = *root;
    while (n != NULL) {
      if (n->frequency == freq && n->value == val) {
        return;
      }

      if (n->frequency > freq) {
        if (n->left == NULL) {
          n->left = new_node(freq, val);
          return;
        }
        n = n->left;
      } else {
        if (n->right == NULL) {
          n->right = new_node(freq, val);
          return;
        }
        n = n->right;
      }
    }
  }

  void huffman_code(struct node *root, char *code, char *result) {
    if (root == NULL) {
      return;
    }

    if (root->left == NULL && root->right == NULL) {
      result[root->value] = code;
      return;
    }

    huffman_code(root->left, strcat(code, "0"), result);
    huffman_code(root->right, strcat(code, "1"), result);
  }

  int main() {
    char *str = "this is an example for huffman coding";
    struct node *root = NULL;

    for (int i = 0; i < strlen(str); i++) {
      insert(&root, str[i], str[i]);
    }

    char *result = malloc(sizeof(char) * 256);
    huffman_code(root, "", result);

    for (int i = 0; i < 256; i++) {
      if (result[i] != '\0') {
        printf("%c: %s\n", i, result[i]);
      }
    }

    return 0;
  }