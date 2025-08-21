//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to sort an array of integers
void sortArray(int arr[], int low, int high) {
  if (low < high) {
    // Divide the array into two parts: left and right
    int mid = (low + high) / 2;
    sortArray(arr, low, mid);
    sortArray(arr, mid + 1, high);
    // Merge the two sorted parts
    merge(arr, low, mid, high);
  }
}

// Function to merge two sorted arrays
void merge(int arr[], int low, int mid, int high) {
  int left[mid - low + 1], right[high - mid];
  int i, j, k;

  // Initialize left and right arrays
  for (i = low; i <= mid; i++) {
    left[i - low] = arr[i];
  }
  for (j = mid + 1; j <= high; j++) {
    right[j - mid] = arr[j];
  }

  // Merge the two arrays
  i = low;
  j = 0;
  k = low;

  while (i <= mid && j <= high) {
    if (left[i - low] <= right[j - mid]) {
      arr[k] = left[i - low];
      i++;
    } else {
      arr[k] = right[j - mid];
      j++;
    }
    k++;
  }

  // Copy remaining elements from left and right arrays
  while (i <= mid) {
    arr[k] = left[i - low];
    i++;
    k++;
  }
  while (j <= high) {
    arr[k] = right[j - mid];
    j++;
    k++;
  }
}

int main() {
  int arr[MAX_LENGTH];
  int n;

  // Ask the user for the number of elements in the array
  printf("Enter the number of elements in the array: ");
  scanf("%d", &n);

  // Initialize the array with random elements
  for (int i = 0; i < n; i++) {
    arr[i] = rand() % 100;
  }

  // Sort the array
  sortArray(arr, 0, n - 1);

  // Print the sorted array
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}