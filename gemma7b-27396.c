//Gemma-7B DATASET v1.0 Category: Memory management ; Style: introspective
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_ALLOCATIONS 10

typedef struct MemoryBlock {
  struct MemoryBlock* next;
  void* data;
  int size;
} MemoryBlock;

MemoryBlock* head = NULL;

void* alloc(int size) {
  if (head == NULL) {
    head = malloc(sizeof(MemoryBlock));
    head->next = NULL;
    head->size = 0;
    head->data = NULL;
  }

  MemoryBlock* current = head;

  for (; current->next != NULL && current->size < size; current = current->next) {}

  if (current->size < size) {
    current->size = size;
    current->data = malloc(size);
  } else {
    return NULL;
  }

  return current->data;
}

void free(void* ptr) {
  MemoryBlock* current = head;

  for (; current->next != NULL && current->data != ptr; current = current->next) {}

  if (current->data == ptr) {
    free(current->data);
    current->size = 0;
    current->data = NULL;
  }
}

int main() {
  alloc(5);
  alloc(10);
  alloc(15);
  alloc(20);

  free(alloc(2));
  free(alloc(12));

  return 0;
}