//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Custom comparator function
int compare(const void *a, const void *b) {
  const int *ia = (const int *)a;
  const int *ib = (const int *)b;
  return *ia - *ib;
}

// Surprising binary search implementation
int binary_search(int *arr, int size, int target) {
  int low = 0;
  int high = size - 1;
  int mid;

  while (low <= high) {
    mid = (low + high) / 2;
    if (arr[mid] == target) {
      return mid;
    } else if (arr[mid] < target) {
      low = mid + 1;
    } else { // if (arr[mid] > target)
      high = mid - 1;
    }
  }

  return -1; // target not found
}

int main() {
  // A small array to search in
  int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Demonstration with a target value
  int target = 38;
  int result = binary_search(arr, size, target);

  // Let's reveal the result in a dramatic way!
  if (result == -1) {
    printf("Alas, the target value (%d) was not found!\n", target);
  } else {
    printf("Eureka! The target value (%d) was found at index %d.\n", target, result);
  }

  // Wait for the user to appreciate the magic.
  getchar();
  return 0;
}