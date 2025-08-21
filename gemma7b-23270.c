//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024

typedef struct Node {
  char data;
  struct Node* next;
} Node;

typedef struct Heap {
  Node* root;
  int size;
} Heap;

Heap* heap_create() {
  Heap* heap = (Heap*)malloc(sizeof(Heap));
  heap->root = NULL;
  heap->size = 0;
  return heap;
}

void heap_insert(Heap* heap, char data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (heap->root == NULL) {
    heap->root = newNode;
  } else {
    Node* traverse = heap->root;
    while (traverse->next) {
      traverse = traverse->next;
    }
    traverse->next = newNode;
  }

  heap->size++;
}

void heap_traverse(Heap* heap) {
  Node* traverse = heap->root;
  while (traverse) {
    printf("%c ", traverse->data);
    traverse = traverse->next;
  }
  printf("\n");
}

int main() {
  Heap* heap = heap_create();

  // Insert data into the heap
  heap_insert(heap, 'a');
  heap_insert(heap, 'c');
  heap_insert(heap, 'e');
  heap_insert(heap, 'g');
  heap_insert(heap, 'i');

  // Traverse the heap
  heap_traverse(heap);

  return 0;
}