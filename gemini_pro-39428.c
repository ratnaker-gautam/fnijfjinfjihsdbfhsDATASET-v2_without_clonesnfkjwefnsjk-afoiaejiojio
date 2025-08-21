//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct node {
  char *data;
  struct node *left;
  struct node *right;
} node_t;

node_t *create_node(char *data) {
  node_t *node = malloc(sizeof(node_t));
  if (node == NULL) {
    return NULL;
  }
  node->data = strdup(data);
  node->left = NULL;
  node->right = NULL;
  return node;
}

void destroy_node(node_t *node) {
  if (node == NULL) {
    return;
  }
  free(node->data);
  free(node);
}

node_t *insert(node_t *root, char *data) {
  if (root == NULL) {
    return create_node(data);
  }
  if (strcmp(data, root->data) < 0) {
    root->left = insert(root->left, data);
  } else {
    root->right = insert(root->right, data);
  }
  return root;
}

node_t *search(node_t *root, char *data) {
  if (root == NULL) {
    return NULL;
  }
  if (strcmp(data, root->data) == 0) {
    return root;
  }
  if (strcmp(data, root->data) < 0) {
    return search(root->left, data);
  } else {
    return search(root->right, data);
  }
}

void print_tree(node_t *root) {
  if (root == NULL) {
    return;
  }
  print_tree(root->left);
  printf("%s\n", root->data);
  print_tree(root->right);
}

void destroy_tree(node_t *root) {
  if (root == NULL) {
    return;
  }
  destroy_tree(root->left);
  destroy_tree(root->right);
  destroy_node(root);
}

int main() {
  node_t *root = NULL;
  char *data[] = {"apple", "banana", "cherry", "dog", "elephant", "fish", "grape", "horse", "ice cream", "juice"};
  int i;

  for (i = 0; i < 10; i++) {
    root = insert(root, data[i]);
  }

  print_tree(root);

  char *search_data = "horse";
  node_t *found = search(root, search_data);
  if (found != NULL) {
    printf("Found %s in the tree\n", found->data);
  } else {
    printf("Did not find %s in the tree\n", search_data);
  }

  destroy_tree(root);
  return 0;
}