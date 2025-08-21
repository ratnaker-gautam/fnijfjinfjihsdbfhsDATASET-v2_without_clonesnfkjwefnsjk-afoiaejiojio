//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: Claude Shannon
// Entropy-encoded XML parser
// by Claude Shannon

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Huffman tree node
typedef struct node {
  unsigned char symbol;
  unsigned int freq;
  struct node *left, *right;
} node;

// Huffman tree
typedef struct tree {
  struct node *root;
} tree;

// XML parser
typedef struct parser {
  FILE *fp;
  tree *tree;
  unsigned int buf;
  unsigned int bits;
} parser;

// Create a new Huffman tree node
node *node_new(unsigned char symbol, unsigned int freq) {
  node *n = malloc(sizeof(node));
  n->symbol = symbol;
  n->freq = freq;
  n->left = n->right = NULL;
  return n;
}

// Create a new Huffman tree
tree *tree_new() {
  tree *t = malloc(sizeof(tree));
  t->root = NULL;
  return t;
}

// Add a symbol to the Huffman tree
void tree_add(tree *t, unsigned char symbol, unsigned int freq) {
  node *n = node_new(symbol, freq);
  if (t->root == NULL) {
    t->root = n;
  } else {
    node *p = t->root;
    while (1) {
      if (freq < p->freq) {
        if (p->left == NULL) {
          p->left = n;
          break;
        } else {
          p = p->left;
        }
      } else {
        if (p->right == NULL) {
          p->right = n;
          break;
        } else {
          p = p->right;
        }
      }
    }
  }
}

// Free a Huffman tree
void tree_free(tree *t) {
  if (t->root != NULL) {
    node_free(t->root);
  }
  free(t);
}

// Free a Huffman tree node
void node_free(node *n) {
  if (n->left != NULL) {
    node_free(n->left);
  }
  if (n->right != NULL) {
    node_free(n->right);
  }
  free(n);
}

// Create a new XML parser
parser *parser_new(FILE *fp) {
  parser *p = malloc(sizeof(parser));
  p->fp = fp;
  p->tree = tree_new();
  p->buf = 0;
  p->bits = 0;
  return p;
}

// Free an XML parser
void parser_free(parser *p) {
  tree_free(p->tree);
  free(p);
}

// Read a bit from the XML file
unsigned int parser_read_bit(parser *p) {
  if (p->bits == 0) {
    p->buf = fgetc(p->fp);
    p->bits = 8;
  }
  unsigned int bit = p->buf & 1;
  p->buf >>= 1;
  p->bits--;
  return bit;
}

// Decode a symbol from the XML file
unsigned char parser_decode_symbol(parser *p) {
  node *n = p->tree->root;
  while (n->left != NULL && n->right != NULL) {
    unsigned int bit = parser_read_bit(p);
    n = bit ? n->right : n->left;
  }
  return n->symbol;
}

// Parse an XML file
void parser_parse(parser *p) {
  while (1) {
    unsigned char symbol = parser_decode_symbol(p);
    if (symbol == EOF) {
      break;
    }
    putchar(symbol);
  }
}

// Main function
int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <xml file>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", argv[1]);
    return 1;
  }

  parser *p = parser_new(fp);
  parser_parse(p);
  parser_free(p);

  fclose(fp);
  return 0;
}