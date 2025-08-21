//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A custom memory allocator that tries to be very fast.
// It uses a simple linked list of free blocks to keep track of available memory.

typedef struct FreeBlock {
  size_t size;
  struct FreeBlock *next;
} FreeBlock;

FreeBlock *freeList = NULL;

void *myMalloc(size_t size) {
  // First, try to find a free block that is big enough.
  FreeBlock *block = freeList;
  while (block != NULL) {
    if (block->size >= size) {
      // Found a big enough block. Split it if necessary.
      if (block->size > size + sizeof(FreeBlock)) {
        FreeBlock *newBlock = (FreeBlock *)((char *)block + sizeof(FreeBlock) + size);
        newBlock->size = block->size - sizeof(FreeBlock) - size;
        newBlock->next = block->next;
        block->size = size;
        block->next = newBlock;
      }
      // Remove the block from the free list.
      if (block == freeList) {
        freeList = block->next;
      } else {
        FreeBlock *prev = freeList;
        while (prev->next != block) {
          prev = prev->next;
        }
        prev->next = block->next;
      }
      // Return a pointer to the data after the free block header.
      return (void *)((char *)block + sizeof(FreeBlock));
    }
    block = block->next;
  }

  // No free block big enough. Allocate a new block from the system.
  block = (FreeBlock *)malloc(size + sizeof(FreeBlock));
  if (block == NULL) {
    return NULL;
  }
  block->size = size;
  block->next = NULL;
  return (void *)((char *)block + sizeof(FreeBlock));
}

void myFree(void *ptr) {
  // Get the free block header from the pointer.
  FreeBlock *block = (FreeBlock *)((char *)ptr - sizeof(FreeBlock));

  // Add the block to the free list.
  if (freeList == NULL) {
    freeList = block;
  } else {
    block->next = freeList;
    freeList = block;
  }

  // Coalesce the block with adjacent free blocks.
  if (block->next != NULL && (char *)block + block->size == (char *)block->next) {
    block->size += block->next->size;
    block->next = block->next->next;
  }
  if (block != freeList && (char *)block + block->size == (char *)freeList) {
    freeList->size += block->size;
    freeList = block;
  }
}

int main() {
  // Allocate some memory using our custom allocator.
  int *array = (int *)myMalloc(100 * sizeof(int));
  if (array == NULL) {
    printf("Error: Could not allocate memory.\n");
    return 1;
  }

  // Use the memory.
  for (int i = 0; i < 100; i++) {
    array[i] = i;
  }

  // Free the memory.
  myFree(array);

  return 0;
}