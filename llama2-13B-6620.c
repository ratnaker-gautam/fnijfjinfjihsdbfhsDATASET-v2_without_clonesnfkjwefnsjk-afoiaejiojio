//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// A function to swap two elements in an array
void swap(int arr[], int i, int j) {
  int temp = arr[i];
  arr[i] = arr[j];
  arr[j] = temp;
}

// A function to sort an array using insertion sort
void insertion_sort(int arr[], int len) {
  int i, j;
  for (i = 1; i < len; i++) {
    // Find the right position for the current element
    for (j = i - 1; j >= 0 && arr[j] > arr[i]; j--) {
      swap(arr, j, i);
    }
  }
}

int main() {
  int arr[MAX_ARRAY_SIZE];
  int i, len;

  // Generate a random array of integers
  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    arr[i] = rand() % 100;
  }

  // Print the initial array
  printf("Initial array: ");
  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Sort the array using insertion sort
  len = MAX_ARRAY_SIZE;
  insertion_sort(arr, len);

  // Print the sorted array
  printf("Sorted array: ");
  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}