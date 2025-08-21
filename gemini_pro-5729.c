//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char data;
  int freq;
  struct node *left;
  struct node *right;
} node;

typedef struct huff_code {
  char code[50];
  int len;
} huff_code;

void create_heap(node *nodes[], int n) {
  for (int i = 0; i < n; i++) {
    nodes[i] = (node *)malloc(sizeof(node));
    nodes[i]->data = '0';
    nodes[i]->freq = 0;
    nodes[i]->left = NULL;
    nodes[i]->right = NULL;
  }
}

void insert_heap(node *nodes[], int *n, char data, int freq) {
  int i = *n;
  nodes[i]->data = data;
  nodes[i]->freq = freq;
  (*n)++;

  while (i > 0) {
    int parent = (i - 1) / 2;
    if (nodes[i]->freq < nodes[parent]->freq) {
      node *temp = nodes[i];
      nodes[i] = nodes[parent];
      nodes[parent] = temp;
      i = parent;
    } else {
      break;
    }
  }
}

node *extract_min(node *nodes[], int *n) {
  node *min = nodes[0];
  (*n)--;
  nodes[0] = nodes[*n];

  int i = 0, left, right, smaller;
  while (i < (*n) / 2) {
    left = 2 * i + 1;
    right = 2 * i + 2;
    smaller = i;

    if (left < *n && nodes[left]->freq < nodes[smaller]->freq) {
      smaller = left;
    }

    if (right < *n && nodes[right]->freq < nodes[smaller]->freq) {
      smaller = right;
    }

    if (smaller != i) {
      node *temp = nodes[i];
      nodes[i] = nodes[smaller];
      nodes[smaller] = temp;
      i = smaller;
    } else {
      break;
    }
  }

  return min;
}

void create_huffman_tree(node *nodes[], int n, node **root) {
  while (n > 1) {
    node *left = extract_min(nodes, &n);
    node *right = extract_min(nodes, &n);

    *root = (node *)malloc(sizeof(node));
    (*root)->data = '\0';
    (*root)->freq = left->freq + right->freq;
    (*root)->left = left;
    (*root)->right = right;

    insert_heap(nodes, &n, (*root)->data, (*root)->freq);
  }
}

void create_huffman_codes(node *root, huff_code *codes, int n, char code[]) {
  if (root->left == NULL && root->right == NULL) {
    strcpy(codes[n].code, code);
    codes[n].len = strlen(code);
    return;
  }

  if (root->left != NULL) {
    char left_code[50];
    strcpy(left_code, code);
    strcat(left_code, "0");
    create_huffman_codes(root->left, codes, n, left_code);
  }

  if (root->right != NULL) {
    char right_code[50];
    strcpy(right_code, code);
    strcat(right_code, "1");
    create_huffman_codes(root->right, codes, n + 1, right_code);
  }
}

void print_encodings(huff_code *codes, int n) {
  for (int i = 0; i < n; i++) {
    printf("%c: %s\n", codes[i].code[0], codes[i].code);
  }
}

int main() {
  char str[] = "The quick brown fox jumps over the lazy dog";

  int freq[256] = {0};
  for (int i = 0; i < strlen(str); i++) {
    freq[str[i]]++;
  }

  int n = 0;
  node *nodes[256];
  create_heap(nodes, 256);

  for (int i = 0; i < 256; i++) {
    if (freq[i] > 0) {
      insert_heap(nodes, &n, i, freq[i]);
    }
  }

  node *root = NULL;
  create_huffman_tree(nodes, n, &root);

  huff_code codes[256];
  int code_len = 0;
  char code[50] = "";

  create_huffman_codes(root, codes, 0, code);

  print_encodings(codes, n);

  return 0;
}