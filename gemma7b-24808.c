//Gemma-7B DATASET v1.0 Category: Memory management ; Style: funny
#include <stdio.h>
#include <stdlib.h>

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
    head->data = malloc(size);
    head->size = size;
  } else if (head->next == NULL) {
    head->next = malloc(sizeof(MemoryBlock));
    head->next->next = NULL;
    head->next->data = malloc(size);
    head->next->size = size;
  } else {
    for (MemoryBlock* current = head; current->next != NULL; current = current->next) {
      if (current->size >= size) {
        current->data = realloc(current->data, size);
        current->size = size;
        return current->data;
      }
    }
    head->next = malloc(sizeof(MemoryBlock));
    head->next->next = NULL;
    head->next->data = malloc(size);
    head->next->size = size;
  }

  return head->data;
}

int main() {
  alloc(10);
  alloc(20);
  alloc(30);
  alloc(40);
  alloc(50);

  return 0;
}