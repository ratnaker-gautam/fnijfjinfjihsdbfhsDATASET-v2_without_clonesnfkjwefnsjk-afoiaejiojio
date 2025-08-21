//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_DEPTH 10

typedef struct node {
  int data;
  struct node *left;
  struct node *right;
} node_t;

node_t *create_node(int data) {
  node_t *node = malloc(sizeof(node_t));
  if (node == NULL) {
    return NULL;
  }
  node->data = data;
  node->left = NULL;
  node->right = NULL;
  return node;
}

void destroy_node(node_t *node) {
  if (node == NULL) {
    return;
  }
  destroy_node(node->left);
  destroy_node(node->right);
  free(node);
}

void insert_node(node_t **root, int data) {
  if (*root == NULL) {
    *root = create_node(data);
    return;
  }
  if (data < (*root)->data) {
    insert_node(&(*root)->left, data);
  } else {
    insert_node(&(*root)->right, data);
  }
}

void print_tree(node_t *root, int depth) {
  if (root == NULL) {
    return;
  }
  for (int i = 0; i < depth; i++) {
    printf("  ");
  }
  printf("%d\n", root->data);
  print_tree(root->left, depth + 1);
  print_tree(root->right, depth + 1);
}

int main() {
  node_t *root = NULL;
  insert_node(&root, 10);
  insert_node(&root, 5);
  insert_node(&root, 15);
  insert_node(&root, 2);
  insert_node(&root, 7);
  insert_node(&root, 12);
  insert_node(&root, 20);
  print_tree(root, 0);
  destroy_node(root);
  return 0;
}