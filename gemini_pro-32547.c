//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Function to swap two elements in an array
void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// Function to perform bubble sort on an array
void bubbleSort(int arr[], int size) {
  bool swapped;
  do {
    swapped = false;
    for (int i = 0; i < size - 1; i++) {
      if (arr[i] > arr[i + 1]) {
        swap(&arr[i], &arr[i + 1]);
        swapped = true;
      }
    }
  } while (swapped);
}

// Function to print an array
void printArray(int arr[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Initialize an array with some random numbers
  int arr[] = {5, 2, 8, 3, 1, 9, 4, 7, 6};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Print the original array
  printf("Original array:\n");
  printArray(arr, size);

  // Sort the array using bubble sort
  bubbleSort(arr, size);

  // Print the sorted array
  printf("\nSorted array:\n");
  printArray(arr, size);

  return 0;
}