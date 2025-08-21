//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 10

// Define a custom memory allocation function
void *my_malloc(size_t size) {
  // Allocate memory using the standard malloc function
  void *ptr = malloc(size);
  if (ptr == NULL) {
    // If the allocation fails, print an error message and exit the program
    fprintf(stderr, "Error: Could not allocate memory.\n");
    exit(1);
  }
  return ptr;
}

// Define a custom memory deallocation function
void my_free(void *ptr) {
  // Deallocate memory using the standard free function
  free(ptr);
}

// Define a custom memory reallocation function
void *my_realloc(void *ptr, size_t size) {
  // Reallocate memory using the standard realloc function
  void *new_ptr = realloc(ptr, size);
  if (new_ptr == NULL) {
    // If the reallocation fails, print an error message and exit the program
    fprintf(stderr, "Error: Could not reallocate memory.\n");
    exit(1);
  }
  return new_ptr;
}

// Define a custom array allocation function
int *my_array_alloc(int size) {
  // Allocate memory for the array using the custom memory allocation function
  int *array = (int *)my_malloc(sizeof(int) * size);
  // Initialize the array elements to zero
  for (int i = 0; i < size; i++) {
    array[i] = 0;
  }
  return array;
}

// Define a custom array deallocation function
void my_array_free(int *array) {
  // Deallocate memory for the array using the custom memory deallocation function
  my_free(array);
}

// Define a custom array reallocation function
int *my_array_realloc(int *array, int size) {
  // Reallocate memory for the array using the custom memory reallocation function
  int *new_array = (int *)my_realloc(array, sizeof(int) * size);
  // Initialize the new array elements to zero
  for (int i = 0; i < size; i++) {
    new_array[i] = 0;
  }
  return new_array;
}

// Define a custom array printing function
void my_array_print(int *array, int size) {
  // Print the array elements
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Define a custom array filling function
void my_array_fill(int *array, int size) {
  // Fill the array elements with random numbers
  for (int i = 0; i < size; i++) {
    array[i] = rand() % 100;
  }
}

int main() {
  // Allocate an array of size ARRAY_SIZE using the custom array allocation function
  int *array = my_array_alloc(ARRAY_SIZE);

  // Fill the array with random numbers using the custom array filling function
  my_array_fill(array, ARRAY_SIZE);

  // Print the array using the custom array printing function
  printf("Original array:\n");
  my_array_print(array, ARRAY_SIZE);

  // Reallocate the array to a larger size using the custom array reallocation function
  int *new_array = my_array_realloc(array, 2 * ARRAY_SIZE);

  // Fill the new array with random numbers using the custom array filling function
  my_array_fill(new_array, 2 * ARRAY_SIZE);

  // Print the new array using the custom array printing function
  printf("Reallocated array:\n");
  my_array_print(new_array, 2 * ARRAY_SIZE);

  // Deallocate the original array using the custom array deallocation function
  my_array_free(array);

  // Deallocate the new array using the custom array deallocation function
  my_array_free(new_array);

  return 0;
}