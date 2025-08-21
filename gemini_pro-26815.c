//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
  char character;
  unsigned int frequency;
  struct Node *left, *right;
} Node;

typedef struct MinHeap {
  int size;
  Node **nodes;
} MinHeap;

MinHeap *create_min_heap(int capacity) {
  MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
  heap->size = 0;
  heap->nodes = (Node **)malloc(sizeof(Node *) * capacity);
  return heap;
}

void swap_nodes(Node **a, Node **b) {
  Node *temp = *a;
  *a = *b;
  *b = temp;
}

void min_heapify(MinHeap *heap, int index) {
  int smallest = index;
  int left = 2 * index + 1;
  int right = 2 * index + 2;
  if (left < heap->size && heap->nodes[left]->frequency < heap->nodes[smallest]->frequency)
    smallest = left;
  if (right < heap->size && heap->nodes[right]->frequency < heap->nodes[smallest]->frequency)
    smallest = right;
  if (smallest != index) {
    swap_nodes(&heap->nodes[index], &heap->nodes[smallest]);
    min_heapify(heap, smallest);
  }
}

Node *extract_min(MinHeap *heap) {
  if (heap->size <= 0)
    return NULL;
  Node *min = heap->nodes[0];
  heap->nodes[0] = heap->nodes[heap->size - 1];
  heap->nodes[heap->size - 1] = NULL;
  heap->size--;
  min_heapify(heap, 0);
  return min;
}

void insert_node(MinHeap *heap, Node *node) {
  heap->nodes[heap->size] = node;
  heap->size++;
  int index = heap->size - 1;
  while (index > 0 && heap->nodes[index]->frequency < heap->nodes[(index - 1) / 2]->frequency) {
    swap_nodes(&heap->nodes[index], &heap->nodes[(index - 1) / 2]);
    index = (index - 1) / 2;
  }
}

Node *build_huffman_tree(char *input, int length) {
  // Create a min heap to store all the characters and their frequencies
  MinHeap *heap = create_min_heap(length);

  // Insert all the characters into the min heap
  for (int i = 0; i < length; i++) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->character = input[i];
    node->frequency = 1;
    node->left = NULL;
    node->right = NULL;
    insert_node(heap, node);
  }

  // Build the Huffman tree by repeatedly extracting the two smallest nodes from the heap and combining them into a new node
  while (heap->size > 1) {
    Node *left = extract_min(heap);
    Node *right = extract_min(heap);
    Node *parent = (Node *)malloc(sizeof(Node));
    parent->character = '\0';
    parent->frequency = left->frequency + right->frequency;
    parent->left = left;
    parent->right = right;
    insert_node(heap, parent);
  }

  // Return the root of the Huffman tree
  return extract_min(heap);
}

void print_codes(Node *root, char *code, int code_length) {
  if (root->left == NULL && root->right == NULL) {
    printf("%c: %s\n", root->character, code);
    return;
  }
  if (root->left != NULL) {
    char new_code[code_length + 1];
    strcpy(new_code, code);
    new_code[code_length] = '0';
    print_codes(root->left, new_code, code_length + 1);
  }
  if (root->right != NULL) {
    char new_code[code_length + 1];
    strcpy(new_code, code);
    new_code[code_length] = '1';
    print_codes(root->right, new_code, code_length + 1);
  }
}

int main() {
  char input[] = "helloworld";
  int length = strlen(input);

  // Build the Huffman tree
  Node *root = build_huffman_tree(input, length);

  // Print the Huffman codes for each character
  printf("Huffman Codes:\n");
  print_codes(root, "", 0);

  return 0;
}