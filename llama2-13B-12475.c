//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to allocate memory dynamically
void* surprise(size_t size) {
  void* memory = NULL;
  // Try to allocate memory with malloc
  if (size > 0) {
    memory = malloc(size);
    if (memory == NULL) {
      // Oh no! Malloc failed! 😱
      printf("Malloc failed! 😱\n");
      return NULL;
    }
  }
  return memory;
}

int main() {
  // Allocate memory for a string
  char* greeting = surprise(20);
  if (greeting == NULL) {
    // Oops! Malloc failed! 😱
    return 1;
  }
  strcpy(greeting, "Hello, world!");

  // Allocate memory for an integer array
  int* numbers = surprise(10 * sizeof(int));
  if (numbers == NULL) {
    // Oh no! Malloc failed! 😱
    return 2;
  }
  for (int i = 0; i < 10; i++) {
    numbers[i] = i * 2;
  }

  // Allocate memory for a dynamic array of strings
  char** strings = surprise((10 * sizeof(char*)) + 1);
  if (strings == NULL) {
    // Gasp! Malloc failed! 😱
    return 3;
  }
  for (int i = 0; i < 10; i++) {
    strings[i] = surprise(20);
    if (strings[i] == NULL) {
      // Oops! Malloc failed! 😱
      return 4;
    }
    strcpy(strings[i], "String #");
    strcat(strings[i], i + 1);
  }

  // Free all the memory
  free(greeting);
  free(numbers);
  for (int i = 0; i < 10; i++) {
    free(strings[i]);
  }
  free(strings);

  return 0;
}