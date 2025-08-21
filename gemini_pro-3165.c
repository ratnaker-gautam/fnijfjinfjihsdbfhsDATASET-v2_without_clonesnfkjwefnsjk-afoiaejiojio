//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Avoid implicit casting and ensure intentional conversion */
#define TO_INT(x) ((int)x)
#define TO_CHAR(x) ((char)x)

/* Make sure this program has the nasty bits it needs to work */
#define ASCII_SIZE 256 /* Enough for all the ASCII characters plus a null terminator */
#define MAX_CODE_LENGTH sizeof(int) * 8 /* Maximum length of a Huffman code in bits, 32 for a 32-bit machine */
#define DEBUG 0 /* Enable this to see the pesky details */

typedef int huffcode[MAX_CODE_LENGTH]; /* A Huffman code is just an array of ints */

/* A Huffman tree node */
typedef struct HTNode {
  int freq; /* The frequency of this character in the input text */
  char c; /* The corresponding character */
  struct HTNode *left; /* The left child */
  struct HTNode *right; /* The right child */
} HTNode;

/* Our trusty Huffman tree */
typedef struct HuffmanTree {
  HTNode *root; /* The root node of the tree */
  huffcode codebook[ASCII_SIZE]; /* The codebook maps characters to their Huffman codes */
} HuffmanTree;

/* Create a new Huffman tree */
HuffmanTree *createHuffmanTree(int *freq, char *chars) {
  HuffmanTree *tree = malloc(sizeof(HuffmanTree));
  if (tree == NULL) return NULL;
  tree->root = NULL;
  for (int i = 0; i < ASCII_SIZE; i++) {
    if (freq[i] > 0) {
      HTNode *node = malloc(sizeof(HTNode));
      if (node == NULL) return NULL;
      node->freq = freq[i];
      node->c = chars[i];
      node->left = node->right = NULL;
      if (tree->root == NULL) {
        tree->root = node; /* This is the first node in the tree */
      } else {
        insertNode(tree->root, node); /* Insert this node into the tree */
      }
    }
  }
  return tree;
}

/* Insert a node into the Huffman tree */
void insertNode(HTNode *root, HTNode *node) {
  if (root == NULL) {
    root = node;
    return;
  }
  if (node->freq < root->freq) {
    insertNode(root->left, node);
  } else {
    insertNode(root->right, node);
  }
}

/* Generate the Huffman codebook */
void generateCodebook(HuffmanTree *tree, huffcode code) {
  if (tree == NULL || tree->root == NULL) return;
  if (tree->root->left == NULL && tree->root->right == NULL) { /* This is a leaf node */
    memcpy(tree->codebook[TO_INT(tree->root->c)], code, sizeof(huffcode));
    return;
  }
  huffcode left_code = {0}; /* The code for the left subtree */
  for (int i = 0; i < MAX_CODE_LENGTH; i++) {
    left_code[i] = code[i];
  }
  left_code[0] |= 1 << 7; /* Set the left subtree bit */
  generateCodebook(tree->root->left, left_code);
  huffcode right_code = {0}; /* The code for the right subtree */
  for (int i = 0; i < MAX_CODE_LENGTH; i++) {
    right_code[i] = code[i];
  }
  right_code[0] &= ~(1 << 7); /* Clear the left subtree bit */
  generateCodebook(tree->root->right, right_code);
}

/* Encode a string using the Huffman codebook */
int encodeString(const char *str, huffcode *codebook, unsigned char *encoded) {
  int encoded_idx = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    for (int j = 0; j < MAX_CODE_LENGTH; j++) {
      if (codebook[TO_INT(str[i])][j] == 0) break;
      encoded[encoded_idx++] = TO_CHAR(codebook[TO_INT(str[i])][j]);
    }
  }
  return encoded_idx;
}

/* Decode a Huffman-encoded string */
int decodeString(const unsigned char *encoded, int len, HuffmanTree *tree, char *decoded) {
  int decoded_idx = 0;
  HTNode *curr = tree->root;
  for (int i = 0; i < len; i++) {
    if ((encoded[i] >> 7) & 1) { /* Left subtree bit is set */
      curr = curr->left;
    } else { /* Right subtree bit is clear */
      curr = curr->right;
    }
    if (curr->left == NULL && curr->right == NULL) { /* This is a leaf node */
      decoded[decoded_idx++] = curr->c;
      curr = tree->root;
    }
  }
  return decoded_idx;
}

/* Print the Huffman tree in a glorious ASCII art representation */
void printHuffmanTree(HTNode *root, int depth) {
  if (root == NULL) return;
  printHuffmanTree(root->right, depth + 1);
  for (int i = 0; i < depth; i++) printf("  ");
  if (root->left == NULL && root->right == NULL) {
    printf("%c (%d)\n", root->c, root->freq); /* This is a leaf node */
  } else {
    printf("%d (%d)\n", root->freq, root->c);
  }
  printHuffmanTree(root->left, depth + 1);
}

/* Destroy the Huffman tree and free all its nodes */
void destroyHuffmanTree(HTNode *root) {
  if (root == NULL) return;
  destroyHuffmanTree(root->left);
  destroyHuffmanTree(root->right);
  free(root);
}

int main() {
  char str[] = "The quick brown fox jumps over the lazy dog";
  int freq[ASCII_SIZE] = {0}; /* The frequency of each character in the string */
  for (int i = 0; str[i] != '\0'; i++) freq[TO_INT(str[i])]++;

  HuffmanTree *tree = createHuffmanTree(freq, str);
  if (tree == NULL) {
    printf("Failed to create Huffman tree\n");
    return EXIT_FAILURE;
  }
  generateCodebook(tree, (huffcode){0});
  unsigned char encoded[strlen(str) * MAX_CODE_LENGTH]; /* The encoded string */
  int encoded_len = encodeString(str, tree->codebook, encoded);

  char decoded[strlen(str)]; /* The decoded string */
  int decoded_len = decodeString(encoded, encoded_len, tree, decoded);

  printf("Original string: %s\n", str);
  printf("Encoded string: ");
  for (int i = 0; i < encoded_len; i++) printf("%02X", encoded[i]);
  printf("\n");
  printf("Decoded string: %s\n", decoded);
  if (strcmp(str, decoded) == 0) {
    printf("Encoding and decoding successful\n");
  } else {
    printf("Encoding and decoding failed\n");
  }

#if DEBUG
  printf("Huffman tree:\n");
  printHuffmanTree(tree->root, 0);
  printf("Codebook:\n");
  for (int i = 0; i < ASCII_SIZE; i++) {
    if (freq[i] > 0) {
      printf("%c: ", TO_CHAR(i));
      for (int j = 0; j < MAX_CODE_LENGTH; j++) {
        printf("%02X", tree->codebook[i][j]);
      }
      printf("\n");
    }
  }
#endif

  destroyHuffmanTree(tree->root);
  free(tree);
  return EXIT_SUCCESS;
}