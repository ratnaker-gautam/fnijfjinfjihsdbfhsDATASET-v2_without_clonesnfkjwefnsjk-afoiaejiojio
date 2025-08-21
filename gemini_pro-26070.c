//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>

// Define a custom memory manager
typedef struct {
  void *base;
  size_t size;
  size_t used;
} MemoryManager;

// Initialize the memory manager
void init_memory_manager(MemoryManager *mm, void *base, size_t size) {
  mm->base = base;
  mm->size = size;
  mm->used = 0;
}

// Allocate memory from the memory manager
void *alloc_memory(MemoryManager *mm, size_t size) {
  if (mm->used + size > mm->size) {
    return NULL;
  }

  void *ptr = mm->base + mm->used;
  mm->used += size;

  return ptr;
}

// Free memory from the memory manager
void free_memory(MemoryManager *mm, void *ptr) {
  if (ptr < mm->base || ptr >= mm->base + mm->size) {
    return;
  }

  mm->used -= (ptr - mm->base);
}

// Example usage of the memory manager
int main() {
  // Create a memory manager with a 1 MB memory pool
  char memory_pool[1024 * 1024];
  MemoryManager mm;
  init_memory_manager(&mm, memory_pool, sizeof(memory_pool));

  // Allocate multiple blocks of memory
  int *ptr1 = (int *) alloc_memory(&mm, sizeof(int));
  char *ptr2 = (char *) alloc_memory(&mm, 100);
  double *ptr3 = (double *) alloc_memory(&mm, sizeof(double));

  // Use the allocated memory
  *ptr1 = 10;
  strcpy(ptr2, "Hello world!");
  *ptr3 = 3.14;

  // Free the allocated memory
  free_memory(&mm, ptr1);
  free_memory(&mm, ptr2);
  free_memory(&mm, ptr3);

  return 0;
}