//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100

// A node in a binary tree
typedef struct node {
  int data;
  struct node *left;
  struct node *right;
} node_t;

// A binary tree
typedef struct tree {
  node_t *root;
  int size;
} tree_t;

// Create a new node
node_t *create_node(int data) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->data = data;
  new_node->left = NULL;
  new_node->right = NULL;
  return new_node;
}

// Insert a new node into a binary tree
void insert_node(tree_t *tree, int data) {
  node_t *new_node = create_node(data);

  if (tree->root == NULL) {
    tree->root = new_node;
  } else {
    node_t *current_node = tree->root;
    while (1) {
      if (data < current_node->data) {
        if (current_node->left == NULL) {
          current_node->left = new_node;
          break;
        } else {
          current_node = current_node->left;
        }
      } else {
        if (current_node->right == NULL) {
          current_node->right = new_node;
          break;
        } else {
          current_node = current_node->right;
        }
      }
    }
  }

  tree->size++;
}

// Print a binary tree in a visual format
void print_tree(tree_t *tree) {
  // Create a queue to store the nodes of the tree
  node_t **queue = malloc(sizeof(node_t *) * MAX_NODES);
  int front = 0;
  int rear = 0;

  // Enqueue the root node
  queue[rear++] = tree->root;

  // While the queue is not empty
  while (front != rear) {
    // Dequeue the front node
    node_t *current_node = queue[front++];

    // Print the data of the current node
    printf("%d ", current_node->data);

    // Enqueue the left and right children of the current node
    if (current_node->left != NULL) {
      queue[rear++] = current_node->left;
    }
    if (current_node->right != NULL) {
      queue[rear++] = current_node->right;
    }
  }

  // Free the queue
  free(queue);
}

// Free a binary tree
void free_tree(tree_t *tree) {
  if (tree->root != NULL) {
    free_tree(tree->root->left);
    free_tree(tree->root->right);
    free(tree->root);
  }
}

// Main function
int main() {
  // Create a new binary tree
  tree_t *tree = malloc(sizeof(tree_t));
  tree->root = NULL;
  tree->size = 0;

  // Insert some nodes into the tree
  insert_node(tree, 10);
  insert_node(tree, 5);
  insert_node(tree, 15);
  insert_node(tree, 2);
  insert_node(tree, 7);
  insert_node(tree, 12);
  insert_node(tree, 20);

  // Print the tree in a visual format
  print_tree(tree);

  // Free the tree
  free_tree(tree);

  return 0;
}