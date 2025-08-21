//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Allocate memory for an array of integers
int* allocate_int_array(int size) {
  printf("Yay! Time to allocate memory for an array of %d integers!\n", size);
  int* array = (int*)malloc(size * sizeof(int));
  if (!array) {
    printf("Oops! Something went wrong! I couldn't allocate memory for the array.\n");
    return NULL;
  }
  printf("Woohoo! Memory allocated successfully!\n");
  return array;
}

// Fill the array with random numbers
void fill_array_with_random_numbers(int* array, int size) {
  printf("Hip-hip-hooray! Let's fill the array with some random numbers!\n");
  for (int i = 0; i < size; i++) {
    array[i] = rand() % 100;
    printf("Ta-da! I put %d at index %d.\n", array[i], i);
  }
}

// Print the array
void print_array(int* array, int size) {
  printf("Drumroll, please! Here are the numbers you've been waiting for:\n");
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Deallocate the memory for the array
void deallocate_array(int* array) {
  printf("Time to say goodbye to the array!\n");
  free(array);
  printf("Poof! The array is gone!\n");
}

int main() {
  int size = 10;
  int* array = allocate_int_array(size);

  if (!array) {
    printf("Uh-oh! Memory allocation failed!\n");
    return EXIT_FAILURE;
  }

  fill_array_with_random_numbers(array, size);
  print_array(array, size);
  deallocate_array(array);

  return EXIT_SUCCESS;
}