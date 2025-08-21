//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print an array
void printArray(int arr[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Function to swap two elements in an array
void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// Function to sort an array using bubble sort
void bubbleSort(int arr[], int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        swap(&arr[j], &arr[j + 1]);
      }
    }
  }
}

// Function to generate a random array
void generateRandomArray(int arr[], int size) {
  srand(time(NULL));
  for (int i = 0; i < size; i++) {
    arr[i] = rand() % 100;
  }
}

int main() {
  // Create an array of size 10
  int arr[10];

  // Generate a random array
  generateRandomArray(arr, 10);

  // Print the unsorted array
  printf("Unsorted array: ");
  printArray(arr, 10);

  // Sort the array using bubble sort
  bubbleSort(arr, 10);

  // Print the sorted array
  printf("Sorted array: ");
  printArray(arr, 10);

  return 0;
}