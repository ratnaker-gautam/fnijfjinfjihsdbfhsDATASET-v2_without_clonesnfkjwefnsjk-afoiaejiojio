//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a function to swap two elements
void swap(int* a, int* b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// Define a function to sort an array of integers
void sort(int arr[], int low, int high) {
  // Base case: If the length of the array is 1 or less, return
  if (low >= high) return;

  // Partition the array into two halves
  int pivot = partition(arr, low, high);

  // Recursively sort the two halves
  sort(arr, low, pivot - 1);
  sort(arr, pivot + 1, high);
}

// Define a function to partition the array around a pivot element
int partition(int arr[], int low, int high) {
  int pivot = arr[low];
  int i = low + 1;
  int j = high;

  // Move elements less than the pivot to the left
  while (i <= j) {
    while (arr[i] <= pivot) {
      i++;
    }
    while (arr[j] > pivot) {
      j--;
    }

    // Swap elements at i and j
    if (i <= j) {
      swap(arr[i], arr[j]);
    }
  }

  // Move the pivot element to its final position
  swap(arr[low], arr[j]);

  return j;
}

// Main function to sort the array
int main() {
  int arr[5] = { 3, 6, 1, 4, 2 };
  int low = 0;
  int high = 4;

  // Sort the array
  sort(arr, low, high);

  // Print the sorted array
  printf("Sorted array: \n");
  for (int i = low; i <= high; i++) {
    printf("%d ", arr[i]);
  }

  return 0;
}