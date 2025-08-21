//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

// Define a node in a binary search tree
typedef struct node {
  char *word;
  int count;
  struct node *left;
  struct node *right;
} node_t;

// Create a new node
node_t *new_node(char *word) {
  node_t *node = malloc(sizeof(node_t));
  node->word = strdup(word);
  node->count = 1;
  node->left = NULL;
  node->right = NULL;
  return node;
}

// Insert a word into a binary search tree
void insert_word(node_t **root, char *word) {
  // If the tree is empty, create a new node
  if (*root == NULL) {
    *root = new_node(word);
    return;
  }

  // Compare the word to the current node's word
  int cmp = strcmp(word, (*root)->word);

  // If the word is less than the current node's word, insert it into the left subtree
  if (cmp < 0) {
    insert_word(&(*root)->left, word);
  }

  // If the word is greater than the current node's word, insert it into the right subtree
  else if (cmp > 0) {
    insert_word(&(*root)->right, word);
  }

  // If the word is equal to the current node's word, increment the count
  else {
    (*root)->count++;
  }
}

// Find a word in a binary search tree
node_t *find_word(node_t *root, char *word) {
  // If the tree is empty, the word is not found
  if (root == NULL) {
    return NULL;
  }

  // Compare the word to the current node's word
  int cmp = strcmp(word, root->word);

  // If the word is less than the current node's word, search the left subtree
  if (cmp < 0) {
    return find_word(root->left, word);
  }

  // If the word is greater than the current node's word, search the right subtree
  else if (cmp > 0) {
    return find_word(root->right, word);
  }

  // If the word is equal to the current node's word, return the node
  else {
    return root;
  }
}

// Print the words in a binary search tree in order
void print_words(node_t *root) {
  // If the tree is empty, there are no words to print
  if (root == NULL) {
    return;
  }

  // Print the words in the left subtree
  print_words(root->left);

  // Print the current node's word
  printf("%s %d\n", root->word, root->count);

  // Print the words in the right subtree
  print_words(root->right);
}

// Free the memory allocated for a binary search tree
void free_tree(node_t *root) {
  // If the tree is empty, there is no memory to free
  if (root == NULL) {
    return;
  }

  // Free the memory allocated for the left subtree
  free_tree(root->left);

  // Free the memory allocated for the right subtree
  free_tree(root->right);

  // Free the memory allocated for the current node
  free(root->word);
  free(root);
}

// Read a file and count the frequency of each word
int main(int argc, char **argv) {
  // Check that the user has provided a filename
  if (argc != 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    exit(1);
  }

  // Open the file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  // Create a binary search tree to store the words and their frequencies
  node_t *root = NULL;

  // Read the file line by line
  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Tokenize the line
    char *token = strtok(line, " ,;:.!?\"\n");
    while (token != NULL) {
      // Convert the token to lowercase
      for (int i = 0; token[i] != '\0'; i++) {
        token[i] = tolower(token[i]);
      }

      // Insert the token into the binary search tree
      insert_word(&root, token);

      // Get the next token
      token = strtok(NULL, " ,;:.!?\"\n");
    }
  }

  // Close the file
  fclose(fp);

  // Print the words and their frequencies
  print_words(root);

  // Free the memory allocated for the binary search tree
  free_tree(root);

  return 0;
}