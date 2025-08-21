//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char data;
  int freq;
  struct node *left;
  struct node *right;
} node;

typedef struct min_heap {
  int size;
  int capacity;
  struct node **array;
} min_heap;

struct min_heap *create_min_heap(int capacity) {
  struct min_heap *heap = (struct min_heap *)malloc(sizeof(struct min_heap));
  heap->size = 0;
  heap->capacity = capacity;
  heap->array = (struct node **)malloc(sizeof(struct node *) * capacity);
  return heap;
}

void swap_nodes(struct node **a, struct node **b) {
  struct node *temp = *a;
  *a = *b;
  *b = temp;
}

void min_heapify(struct min_heap *heap, int i) {
  int left = 2 * i + 1;
  int right = 2 * i + 2;
  int smallest = i;
  if (left < heap->size && heap->array[left]->freq < heap->array[i]->freq) {
    smallest = left;
  }
  if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq) {
    smallest = right;
  }
  if (smallest != i) {
    swap_nodes(&heap->array[i], &heap->array[smallest]);
    min_heapify(heap, smallest);
  }
}

struct node *extract_min(struct min_heap *heap) {
  if (heap->size == 0) {
    return NULL;
  }
  struct node *root = heap->array[0];
  heap->array[0] = heap->array[heap->size - 1];
  heap->size--;
  min_heapify(heap, 0);
  return root;
}

void insert_node(struct min_heap *heap, struct node *node) {
  if (heap->size == heap->capacity) {
    return;
  }
  heap->array[heap->size] = node;
  heap->size++;
  int i = heap->size - 1;
  while (i > 0 && heap->array[i]->freq < heap->array[(i - 1) / 2]->freq) {
    swap_nodes(&heap->array[i], &heap->array[(i - 1) / 2]);
    i = (i - 1) / 2;
  }
}

struct node *create_node(char data, int freq) {
  struct node *node = (struct node *)malloc(sizeof(struct node));
  node->data = data;
  node->freq = freq;
  node->left = NULL;
  node->right = NULL;
  return node;
}

struct node *build_huffman_tree(char *str, int n) {
  struct min_heap *heap = create_min_heap(n);
  for (int i = 0; i < n; i++) {
    struct node *node = create_node(str[i], 1);
    insert_node(heap, node);
  }
  while (heap->size > 1) {
    struct node *left = extract_min(heap);
    struct node *right = extract_min(heap);
    struct node *node = create_node(' ', left->freq + right->freq);
    node->left = left;
    node->right = right;
    insert_node(heap, node);
  }
  return extract_min(heap);
}

void print_huffman_codes(struct node *root, char *code) {
  if (root == NULL) {
    return;
  }
  if (root->data != ' ') {
    printf("%c: %s\n", root->data, code);
  }
  print_huffman_codes(root->left, strcat(code, "0"));
  print_huffman_codes(root->right, strcat(code, "1"));
}

int main() {
  char str[] = "cyberpunk";
  int n = strlen(str);
  struct node *root = build_huffman_tree(str, n);
  char code[n];
  code[n] = '\0';
  print_huffman_codes(root, code);
  return 0;
}