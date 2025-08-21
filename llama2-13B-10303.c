//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

// Declare a function to allocate memory for a string
void* my_malloc(size_t size) {
  void* ptr = malloc(size);
  if (ptr == NULL) {
    printf("Oops! Ran out of memory :(");
    return NULL;
  }
  printf("Memory allocated at %p\n", ptr);
  return ptr;
}

// Declare a function to free memory
void my_free(void* mem) {
  free(mem);
  printf("Memory freed at %p\n", mem);
}

int main() {
  // Allocate memory for a string
  char* str = my_malloc(strlen("Hello, world!") + 1);
  if (str == NULL) {
    return 1;
  }

  // Copy the string into the allocated memory
  strcpy(str, "Hello, world!");

  // Free the memory
  my_free(str);

  // Allocate memory for another string
  str = my_malloc(strlen("Goodbye, cruel world!") + 1);
  if (str == NULL) {
    return 1;
  }

  // Copy the string into the allocated memory
  strcpy(str, "Goodbye, cruel world!");

  // Free the memory
  my_free(str);

  return 0;
}