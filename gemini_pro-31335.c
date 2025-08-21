//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of integers
  int array[ARRAY_SIZE];

  // Fill the array with random numbers
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand();
  }

  // Display the original array
  printf("Original array:\n");
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%d\t", array[i]);
  }

  // Sort the array in ascending order using the selection sort algorithm

  int min, temp;

  for (int i = 0; i < ARRAY_SIZE; i++) {
    min = i;
    for (int j = i + 1; j < ARRAY_SIZE; j++) {
      if (array[j] < array[min]) {
        min = j;
      }
    }
    if (min != i) {
      temp = array[i];
      array[i] = array[min];
      array[min] = temp;
    }
  }
  // Display the sorted array
  printf("\n\nSorted array ascending:\n");
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%d\t", array[i]);
  }

  // Sort the array in descending order using the selection sort algorithm

  for (int i = 0; i < ARRAY_SIZE; i++) {
    min = i;
    for (int j = i + 1; j < ARRAY_SIZE; j++) {
      if (array[j] > array[min]) {
        min = j;
      }
    }
    if (min != i) {
      temp = array[i];
      array[i] = array[min];
      array[min] = temp;
    }
  }

  // Display the sorted array
  printf("\n\nSorted array descending:\n");
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%d\t", array[i]);
  }

  return 0;
}