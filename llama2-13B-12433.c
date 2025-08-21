//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: careful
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
  int i, j, temp;

  // loop through the array from the second element to the end
  for (i = 1; i < len; i++) {
    // find the right position for the current element
    for (j = i - 1; j >= 0 && arr[j] > arr[i]; j--) {
      // swap the current element with its previous position
      swap(arr, j, i);
    }
  }
}

// The main function
int main() {
  int arr[MAX_ARRAY_SIZE] = {4, 2, 7, 1, 3};
  int len = sizeof(arr) / sizeof(arr[0]);

  // Print the unsorted array
  printf("Unsorted array: ");
  for (int i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Sort the array using insertion sort
  insertion_sort(arr, len);

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}