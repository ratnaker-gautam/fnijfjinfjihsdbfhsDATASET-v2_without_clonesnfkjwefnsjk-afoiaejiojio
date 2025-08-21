//Code Llama-13B DATASET v1.0 Category: Data structures visualization ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEIGHT 100
#define MAX_WIDTH 100

// Structure to represent a node in the tree
typedef struct node {
  int value;
  struct node *left;
  struct node *right;
} Node;

// Structure to represent the tree
typedef struct tree {
  Node *root;
} Tree;

// Function to create a new node
Node *create_node(int value) {
  Node *node = (Node *)malloc(sizeof(Node));
  node->value = value;
  node->left = NULL;
  node->right = NULL;
  return node;
}

// Function to insert a node into the tree
void insert_node(Tree *tree, int value) {
  Node *node = create_node(value);
  if (tree->root == NULL) {
    tree->root = node;
    return;
  }

  Node *curr = tree->root;
  while (curr != NULL) {
    if (curr->value == value) {
      // Value already exists in the tree
      return;
    } else if (curr->value < value) {
      if (curr->right == NULL) {
        curr->right = node;
        return;
      }
      curr = curr->right;
    } else {
      if (curr->left == NULL) {
        curr->left = node;
        return;
      }
      curr = curr->left;
    }
  }
}

// Function to print the tree
void print_tree(Tree *tree) {
  if (tree->root == NULL) {
    printf("Tree is empty.\n");
    return;
  }

  printf("Tree: ");
  print_tree_recursive(tree->root, 0);
  printf("\n");
}

// Recursive function to print the tree
void print_tree_recursive(Node *node, int level) {
  if (node == NULL) {
    return;
  }

  print_tree_recursive(node->left, level + 1);

  for (int i = 0; i < level; i++) {
    printf(" ");
  }
  printf("%d\n", node->value);

  print_tree_recursive(node->right, level + 1);
}

int main() {
  Tree *tree = (Tree *)malloc(sizeof(Tree));
  tree->root = NULL;

  insert_node(tree, 10);
  insert_node(tree, 5);
  insert_node(tree, 3);
  insert_node(tree, 2);
  insert_node(tree, 1);
  insert_node(tree, 4);
  insert_node(tree, 7);
  insert_node(tree, 6);
  insert_node(tree, 8);
  insert_node(tree, 9);

  print_tree(tree);

  return 0;
}