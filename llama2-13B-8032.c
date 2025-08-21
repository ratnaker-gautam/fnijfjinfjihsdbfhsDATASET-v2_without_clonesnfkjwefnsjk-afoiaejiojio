//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define SWAP(a, b) { int temp = a; a = b; b = temp; }

void sort(int arr[], int low, int high) {
  int mid = (low + high) / 2;
  if (low == high) return; // base case: array has only one element
  sort(arr, low, mid); // recurse on left half
  sort(arr, mid + 1, high); // recurse on right half
  merge(arr, low, mid, high); // merge left and right halves
}

void merge(int arr[], int low, int mid, int high) {
  int left[mid - low + 1]; // left half of array
  int right[high - mid + 1]; // right half of array
  int i, j, k;

  // merge left and right halves into a single sorted array
  for (i = low; i <= mid; i++) {
    left[i - low] = arr[i];
  }
  for (j = mid + 1; j <= high; j++) {
    right[j - mid] = arr[j];
  }
  k = low;
  while (k <= mid && j <= high) {
    if (left[k - low] <= right[j - mid]) {
      arr[k] = left[k - low];
    } else {
      arr[k] = right[j - mid];
    }
    k++;
    j++;
  }
  while (k <= mid) {
    arr[k] = left[k - low];
    k++;
  }
  while (j <= high) {
    arr[j] = right[j - mid];
    j++;
  }
}

int main() {
  int arr[10] = {6, 2, 3, 1, 8, 4, 5, 9, 7};
  int n = sizeof(arr) / sizeof(arr[0]);
  sort(arr, 0, n - 1);
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  return 0;
}