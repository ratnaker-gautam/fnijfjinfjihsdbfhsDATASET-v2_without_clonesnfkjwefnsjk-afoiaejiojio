//Gemma-7B DATASET v1.0 Category: Memory management ; Style: Donald Knuth
#include <stdlib.h>

typedef struct Node {
  struct Node* next;
  int data;
} Node;

typedef struct Heap {
  Node** nodes;
  int size;
  int capacity;
} Heap;

Heap* heap_create(int capacity) {
  Heap* heap = malloc(sizeof(Heap));
  heap->nodes = malloc(sizeof(Node*) * capacity);
  heap->size = 0;
  heap->capacity = capacity;
  return heap;
}

void heap_insert(Heap* heap, int data) {
  Node* node = malloc(sizeof(Node));
  node->data = data;
  node->next = NULL;

  heap->nodes[heap->size++] = node;

  bubble_sort(heap->nodes, heap->size);
}

void bubble_sort(Node** arr, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (arr[i]->data > arr[j]->data) {
        swap(arr[i], arr[j]);
      }
    }
  }
}

void swap(Node* a, Node* b) {
  int tmp = a->data;
  a->data = b->data;
  b->data = tmp;
}

int main() {
  Heap* heap = heap_create(10);

  heap_insert(heap, 5);
  heap_insert(heap, 3);
  heap_insert(heap, 8);
  heap_insert(heap, 2);
  heap_insert(heap, 4);

  for (int i = 0; i < heap->size; i++) {
    printf("%d ", heap->nodes[i]->data);
  }

  printf("\n");

  return 0;
}