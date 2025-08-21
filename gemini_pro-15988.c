//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define the size of the array.
#define SIZE 100

// Function to swap two elements in an array.
void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// Function to sort an array using the bubble sort algorithm.
void bubble_sort(int *arr, int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        swap(&arr[j], &arr[j + 1]);
      }
    }
  }
}

// Function to print an array.
void print_array(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Main function.
int main() {
  // Create an array of random numbers.
  int arr[SIZE];
  for (int i = 0; i < SIZE; i++) {
    arr[i] = rand() % 100;
  }

  // Print the unsorted array.
  printf("Unsorted array:\n");
  print_array(arr, SIZE);

  // Sort the array using the bubble sort algorithm.
  bubble_sort(arr, SIZE);

  // Print the sorted array.
  printf("Sorted array:\n");
  print_array(arr, SIZE);

  return 0;
}