//Code Llama-13B DATASET v1.0 Category: Binary search trees ; Style: excited
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    typedef struct node {
      int data;
      struct node *left;
      struct node *right;
    } node;

    node* createNode(int data) {
      node *newNode = (node*)malloc(sizeof(node));
      newNode->data = data;
      newNode->left = NULL;
      newNode->right = NULL;
      return newNode;
    }

    void insertNode(node** root, int data) {
      if (*root == NULL) {
        *root = createNode(data);
        return;
      }

      node *curr = *root;
      while (curr != NULL) {
        if (data < curr->data) {
          if (curr->left == NULL) {
            curr->left = createNode(data);
            return;
          }
          curr = curr->left;
        } else {
          if (curr->right == NULL) {
            curr->right = createNode(data);
            return;
          }
          curr = curr->right;
        }
      }
    }

    node* searchNode(node* root, int data) {
      if (root == NULL) {
        return NULL;
      }

      if (root->data == data) {
        return root;
      }

      if (data < root->data) {
        return searchNode(root->left, data);
      } else {
        return searchNode(root->right, data);
      }
    }

    void printTree(node* root) {
      if (root == NULL) {
        return;
      }

      printTree(root->left);
      printf("%d ", root->data);
      printTree(root->right);
    }

    int main() {
      node* root = NULL;
      insertNode(&root, 5);
      insertNode(&root, 3);
      insertNode(&root, 7);
      insertNode(&root, 2);
      insertNode(&root, 4);
      insertNode(&root, 6);
      insertNode(&root, 8);

      printTree(root);

      node* searchResult = searchNode(root, 4);
      if (searchResult != NULL) {
        printf("Found node with value %d\n", searchResult->data);
      } else {
        printf("Node with value %d not found\n", 4);
      }

      return 0;
    }