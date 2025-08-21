//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
  char *word;
  int count;
  struct node *left;
  struct node *right;
};

struct node *create_node(char *word) {
  struct node *new_node = malloc(sizeof(struct node));
  new_node->word = malloc(strlen(word) + 1);
  strcpy(new_node->word, word);
  new_node->count = 1;
  new_node->left = NULL;
  new_node->right = NULL;
  return new_node;
}

void insert_node(struct node **root, char *word) {
  if (*root == NULL) {
    *root = create_node(word);
  } else if (strcmp(word, (*root)->word) < 0) {
    insert_node(&(*root)->left, word);
  } else if (strcmp(word, (*root)->word) > 0) {
    insert_node(&(*root)->right, word);
  } else {
    (*root)->count++;
  }
}

void print_node(struct node *node) {
  printf("%s: %d\n", node->word, node->count);
}

void print_tree(struct node *root) {
  if (root == NULL) {
    return;
  }
  print_tree(root->left);
  print_node(root);
  print_tree(root->right);
}

void free_node(struct node *node) {
  free(node->word);
  free(node);
}

void free_tree(struct node *root) {
  if (root == NULL) {
    return;
  }
  free_tree(root->left);
  free_tree(root->right);
  free_node(root);
}

int main() {
  struct node *root = NULL;
  char *words[] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
  int num_words = sizeof(words) / sizeof(char *);

  for (int i = 0; i < num_words; i++) {
    insert_node(&root, words[i]);
  }

  print_tree(root);

  free_tree(root);

  return 0;
}