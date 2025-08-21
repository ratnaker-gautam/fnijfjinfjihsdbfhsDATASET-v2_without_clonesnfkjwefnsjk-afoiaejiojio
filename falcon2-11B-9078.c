//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int key;
  struct Node *left, *right;
} Node;

Node *insert(Node *root, int key) {
  if (root == NULL) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = key;
    n->left = NULL;
    n->right = NULL;
    return n;
  }

  if (key < root->key) {
    root->left = insert(root->left, key);
  } else if (key > root->key) {
    root->right = insert(root->right, key);
  }

  return root;
}

int main() {
  Node *root = NULL;

  root = insert(root, 5);
  root = insert(root, 3);
  root = insert(root, 7);
  root = insert(root, 2);
  root = insert(root, 4);
  root = insert(root, 6);
  root = insert(root, 8);
  root = insert(root, 1);

  printf("In order traversal: ");
  inorder(root);
  printf("\n");

  printf("Preorder traversal: ");
  preorder(root);
  printf("\n");

  printf("Postorder traversal: ");
  postorder(root);
  printf("\n");

  return 0;
}

void inorder(Node *node) {
  if (node == NULL) {
    return;
  }

  inorder(node->left);
  printf("%d ", node->key);
  inorder(node->right);
}

void preorder(Node *node) {
  if (node == NULL) {
    return;
  }

  printf("%d ", node->key);
  preorder(node->left);
  preorder(node->right);
}

void postorder(Node *node) {
  if (node == NULL) {
    return;
  }

  postorder(node->left);
  postorder(node->right);
  printf("%d ", node->key);
}