//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// A binary search tree (BST) is a data structure that stores data in a way that allows for efficient searching and retrieval.
// BSTs are often used to implement dictionaries, sets, and other data structures that require fast lookups.

// A BST is composed of nodes, each of which contains a key and a value.
// The key is used to identify the node and the value is the data that is stored in the node.
// Each node also has two child nodes, a left child and a right child.
// The left child contains nodes with keys that are less than the key of the parent node, and the right child contains nodes with keys that are greater than the key of the parent node.

// This structure represents a node in a BST.
struct bst_node {
  int key;
  int value;
  struct bst_node *left;
  struct bst_node *right;
};

// This function creates a new BST node with the given key and value.
struct bst_node *bst_create_node(int key, int value) {
  struct bst_node *node = (struct bst_node *)malloc(sizeof(struct bst_node));
  if (node == NULL) {
    return NULL;
  }

  node->key = key;
  node->value = value;
  node->left = NULL;
  node->right = NULL;

  return node;
}

// This function inserts a new node with the given key and value into the BST.
void bst_insert(struct bst_node **root, int key, int value) {
  if (*root == NULL) {
    *root = bst_create_node(key, value);
  } else if (key < (*root)->key) {
    bst_insert(&(*root)->left, key, value);
  } else if (key > (*root)->key) {
    bst_insert(&(*root)->right, key, value);
  }
}

// This function searches for a node with the given key in the BST.
struct bst_node *bst_search(struct bst_node *root, int key) {
  if (root == NULL) {
    return NULL;
  } else if (key == root->key) {
    return root;
  } else if (key < root->key) {
    return bst_search(root->left, key);
  } else {
    return bst_search(root->right, key);
  }
}

// This function prints the BST in preorder traversal.
void bst_print_preorder(struct bst_node *root) {
  if (root != NULL) {
    printf("%d ", root->key);
    bst_print_preorder(root->left);
    bst_print_preorder(root->right);
  }
}

// This function prints the BST in inorder traversal.
void bst_print_inorder(struct bst_node *root) {
  if (root != NULL) {
    bst_print_inorder(root->left);
    printf("%d ", root->key);
    bst_print_inorder(root->right);
  }
}

// This function prints the BST in postorder traversal.
void bst_print_postorder(struct bst_node *root) {
  if (root != NULL) {
    bst_print_postorder(root->left);
    bst_print_postorder(root->right);
    printf("%d ", root->key);
  }
}

// This function deletes a node with the given key from the BST.
void bst_delete(struct bst_node **root, int key) {
  if (*root == NULL) {
    return;
  } else if (key < (*root)->key) {
    bst_delete(&(*root)->left, key);
  } else if (key > (*root)->key) {
    bst_delete(&(*root)->right, key);
  } else {
    if ((*root)->left == NULL) {
      struct bst_node *temp = *root;
      *root = (*root)->right;
      free(temp);
    } else if ((*root)->right == NULL) {
      struct bst_node *temp = *root;
      *root = (*root)->left;
      free(temp);
    } else {
      struct bst_node *temp = (*root)->right;
      while (temp->left != NULL) {
        temp = temp->left;
      }

      (*root)->key = temp->key;
      (*root)->value = temp->value;

      bst_delete(&(*root)->right, temp->key);
    }
  }
}

// This function destroys the BST.
void bst_destroy(struct bst_node *root) {
  if (root != NULL) {
    bst_destroy(root->left);
    bst_destroy(root->right);
    free(root);
  }
}

// This is a test function that creates a BST and inserts some nodes into it.
void test_bst() {
  struct bst_node *root = NULL;

  bst_insert(&root, 10, 10);
  bst_insert(&root, 5, 5);
  bst_insert(&root, 15, 15);
  bst_insert(&root, 2, 2);
  bst_insert(&root, 7, 7);
  bst_insert(&root, 12, 12);
  bst_insert(&root, 20, 20);

  printf("Preorder traversal: ");
  bst_print_preorder(root);
  printf("\n");

  printf("Inorder traversal: ");
  bst_print_inorder(root);
  printf("\n");

  printf("Postorder traversal: ");
  bst_print_postorder(root);
  printf("\n");

  struct bst_node *node = bst_search(root, 12);
  if (node != NULL) {
    printf("Found node with key %d and value %d\n", node->key, node->value);
  } else {
    printf("Node with key 12 not found\n");
  }

  bst_delete(&root, 12);

  printf("Preorder traversal after deleting node with key 12: ");
  bst_print_preorder(root);
  printf("\n");

  bst_destroy(root);
}

// This is the main function.
int main() {
  test_bst();

  return 0;
}