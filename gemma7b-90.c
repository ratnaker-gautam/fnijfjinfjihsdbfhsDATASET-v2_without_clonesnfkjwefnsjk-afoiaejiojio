//Gemma-7B DATASET v1.0 Category: Memory management ; Style: future-proof
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_ALLOCATIONS 1024

typedef struct MemoryBlock {
  struct MemoryBlock* next;
  void* data;
  int size;
} MemoryBlock;

MemoryBlock* head = NULL;

void* alloc(int size) {
  if (head == NULL) {
    head = malloc(sizeof(MemoryBlock));
  }

  MemoryBlock* current = head;

  while (current->next != NULL) {
    current = current->next;
  }

  current->next = malloc(size);
  current->size = size;

  return current->next;
}

void free(void* ptr) {
  MemoryBlock* current = head;

  while (current->next != NULL) {
    if (ptr == current->next) {
      free(current->next);
      current->next = NULL;
      return;
    }

    current = current->next;
  }

  printf("Error: pointer not found.\n");
}

int main() {
  alloc(10);
  alloc(20);
  alloc(30);
  alloc(40);

  free(alloc(50));

  return 0;
}