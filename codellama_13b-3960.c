//Code Llama-13B DATASET v1.0 Category: Huffman Coding Implementation ; Style: medieval
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <ctype.h>

  typedef struct node {
    char data;
    int frequency;
    struct node *left;
    struct node *right;
  } node;

  node *create_node(char data, int frequency) {
    node *new_node = malloc(sizeof(node));
    new_node->data = data;
    new_node->frequency = frequency;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
  }

  void add_node(node *root, char data, int frequency) {
    if (root == NULL) {
      root = create_node(data, frequency);
    } else if (root->frequency > frequency) {
      add_node(root->left, data, frequency);
    } else if (root->frequency < frequency) {
      add_node(root->right, data, frequency);
    }
  }

  void huffman_coding(node *root, char *data, int *code) {
    if (root == NULL) {
      return;
    }
    code[root->data] = 1;
    if (root->left != NULL) {
      huffman_coding(root->left, data, code);
    }
    if (root->right != NULL) {
      huffman_coding(root->right, data, code);
    }
  }

  void print_huffman_coding(node *root, int *code) {
    if (root == NULL) {
      return;
    }
    printf("%c: ", root->data);
    for (int i = 0; i < 8; i++) {
      printf("%d", code[root->data] >> i & 1);
    }
    printf("\n");
    if (root->left != NULL) {
      print_huffman_coding(root->left, code);
    }
    if (root->right != NULL) {
      print_huffman_coding(root->right, code);
    }
  }

  int main() {
    node *root = NULL;
    char data[] = "hello world";
    int frequency[128] = {0};
    int code[128] = {0};

    for (int i = 0; i < strlen(data); i++) {
      frequency[data[i]]++;
    }

    for (int i = 0; i < 128; i++) {
      add_node(root, i, frequency[i]);
    }

    huffman_coding(root, data, code);
    print_huffman_coding(root, code);

    return 0;
  }