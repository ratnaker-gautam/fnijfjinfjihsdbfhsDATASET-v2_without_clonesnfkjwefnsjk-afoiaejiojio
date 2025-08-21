//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

// Define the number of elements in the array
#define ARRAY_SIZE 1000000

// Define the type of the elements in the array
typedef int32_t element_t;

// Declare the array
element_t array[ARRAY_SIZE];

// Initialize the array with random values
void initialize_array() {
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand();
  }
}

// Sort the array using the quicksort algorithm
void quicksort(element_t *array, int left, int right) {
  if (left >= right) {
    return;
  }

  int pivot = array[(left + right) / 2];
  int i = left;
  int j = right;

  while (i <= j) {
    while (array[i] < pivot) {
      i++;
    }

    while (array[j] > pivot) {
      j--;
    }

    if (i <= j) {
      element_t temp = array[i];
      array[i] = array[j];
      array[j] = temp;

      i++;
      j--;
    }
  }

  quicksort(array, left, j);
  quicksort(array, i, right);
}

// Find the median of the array
element_t find_median() {
  quicksort(array, 0, ARRAY_SIZE - 1);

  if (ARRAY_SIZE % 2 == 0) {
    return (array[ARRAY_SIZE / 2] + array[ARRAY_SIZE / 2 - 1]) / 2;
  } else {
    return array[ARRAY_SIZE / 2];
  }
}

// Print the median of the array
void print_median() {
  element_t median = find_median();
  printf("The median of the array is: %d\n", median);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the array
  initialize_array();

  // Find the median of the array
  print_median();

  return 0;
}