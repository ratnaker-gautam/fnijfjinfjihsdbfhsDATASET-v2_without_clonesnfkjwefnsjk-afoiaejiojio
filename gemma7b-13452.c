//Gemma-7B DATASET v1.0 Category: Memory management ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_MEMORY 1024

typedef struct MemBlock {
  void* data;
  struct MemBlock* next;
} MemBlock;

MemBlock* head = NULL;

void* allocMem(int size) {
  MemBlock* newBlock = (MemBlock*)malloc(sizeof(MemBlock) + size);
  newBlock->data = (void*)malloc(size);
  newBlock->next = head;
  head = newBlock;
  return newBlock->data;
}

void freeMem(void* ptr) {
  MemBlock* current = head;
  MemBlock* previous = NULL;
  while (current) {
    if (current->data == ptr) {
      if (previous) {
        previous->next = current->next;
      } else {
        head = current->next;
      }
      free(current->data);
      free(current);
      return;
    }
    previous = current;
    current = current->next;
  }
  return NULL;
}

int main() {
  allocMem(10);
  allocMem(20);
  allocMem(30);
  allocMem(40);

  freeMem(allocMem(50));

  return 0;
}