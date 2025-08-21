//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Function to compare two integers
int compare(const void *a, const void *b) {
  return *(int *)a - *(int *)b;
}

// Function to print an array of integers
void printArray(int *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Function to sort an array of integers in ascending order
void sortAscending(int *array, int size) {
  qsort(array, size, sizeof(int), compare);
}

// Function to sort an array of integers in descending order
void sortDescending(int *array, int size) {
  qsort(array, size, sizeof(int), compare);
  for (int i = 0, j = size - 1; i < j; i++, j--) {
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
  }
}

// Function to sort an array of integers in random order
void sortRandom(int *array, int size) {
  for (int i = 0; i < size; i++) {
    int j = rand() % size;
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
  }
}

// Main function
int main() {
  // Create an array of integers
  int array[] = {5, 3, 1, 2, 4};
  int size = sizeof(array) / sizeof(array[0]);

  // Print the original array
  printf("Original array: ");
  printArray(array, size);

  // Sort the array in ascending order
  sortAscending(array, size);

  // Print the sorted array in ascending order
  printf("Sorted array in ascending order: ");
  printArray(array, size);

  // Sort the array in descending order
  sortDescending(array, size);

  // Print the sorted array in descending order
  printf("Sorted array in descending order: ");
  printArray(array, size);

  // Sort the array in random order
  sortRandom(array, size);

  // Print the sorted array in random order
  printf("Sorted array in random order: ");
  printArray(array, size);

  return 0;
}