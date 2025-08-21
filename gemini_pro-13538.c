//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: beginner-friendly
// A Beginner's Guide to Memory Management in C

#include <stdio.h>
#include <stdlib.h>

// Function to allocate memory
int *allocate_memory(int size) {
  // Allocate memory using malloc
  int *ptr = (int *) malloc(size * sizeof(int));

  // Check if memory allocation was successful
  if (ptr == NULL) {
    printf("Error: Memory allocation failed.\n");
    exit(1);
  }

  // Return the pointer to the allocated memory
  return ptr;
}

// Function to free memory
void free_memory(int *ptr) {
  // Free the memory pointed to by ptr
  free(ptr);

  // Set the pointer to NULL to prevent dangling pointers
  ptr = NULL;
}

// Main program
int main() {
  // Declare a pointer to store the allocated memory
  int *ptr;

  // Allocate memory for an array of 10 integers
  ptr = allocate_memory(10);

  // Initialize the array with values
  for (int i = 0; i < 10; i++) {
    ptr[i] = i;
  }

  // Print the values of the array
  printf("Array values:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", ptr[i]);
  }
  printf("\n");

  // Free the memory allocated for the array
  free_memory(ptr);

  return 0;
}