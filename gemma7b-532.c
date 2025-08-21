//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct Node {
  int data;
  struct Node* next;
} Node;

typedef struct Heap {
  Node** nodes;
  int size;
  int capacity;
} Heap;

Heap* createHeap(int capacity) {
  Heap* heap = malloc(sizeof(Heap));
  heap->nodes = NULL;
  heap->size = 0;
  heap->capacity = capacity;
  return heap;
}

void insertHeap(Heap* heap, int data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (heap->nodes == NULL) {
    heap->nodes = newNode;
  } else {
    Node* lastNode = heap->nodes;
    while (lastNode->next != NULL) {
      lastNode = lastNode->next;
    }
    lastNode->next = newNode;
  }

  heap->size++;
}

int extractHeap(Heap* heap) {
  if (heap->size == 0) {
    return -1;
  }

  int data = heap->nodes[0]->data;
  Node* firstNode = heap->nodes[0];
  heap->nodes[0] = heap->nodes[heap->size - 1];
  heap->size--;

  free(firstNode);

  return data;
}

int main() {
  Heap* heap = createHeap(10);

  insertHeap(heap, 5);
  insertHeap(heap, 3);
  insertHeap(heap, 8);
  insertHeap(heap, 2);
  insertHeap(heap, 4);

  int data = extractHeap(heap);
  printf("Extracted data: %d\n", data);

  data = extractHeap(heap);
  printf("Extracted data: %d\n", data);

  return 0;
}