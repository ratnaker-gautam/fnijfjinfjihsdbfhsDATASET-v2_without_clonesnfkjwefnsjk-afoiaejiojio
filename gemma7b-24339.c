//Gemma-7B DATASET v1.0 Category: Memory management ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>

#define MAX_MEMORY 1024

struct MemBlock {
  struct MemBlock* next;
  void* data;
  int size;
};

struct MemBlock* head = NULL;

void* alloc(int size) {
  struct MemBlock* newBlock = malloc(sizeof(struct MemBlock) + size);
  newBlock->size = size;
  newBlock->next = head;
  head = newBlock;
  return newBlock->data;
}

void free(void* ptr) {
  struct MemBlock* currentBlock = head;
  struct MemBlock* previousBlock = NULL;

  while (currentBlock) {
    if (ptr == currentBlock->data) {
      if (previousBlock) {
        previousBlock->next = currentBlock->next;
      } else {
        head = currentBlock->next;
      }
      free(currentBlock);
      return;
    }
    previousBlock = currentBlock;
    currentBlock = currentBlock->next;
  }

  printf("Error: Memory block not found.\n");
  return NULL;
}

int main() {
  alloc(50);
  alloc(20);
  alloc(30);

  free(alloc(10));
  free(alloc(20));

  return 0;
}