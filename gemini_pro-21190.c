//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Define a custom comparator function for qsort()
int compare_ints(const void *a, const void *b) {
  int *ia = (int *)a;
  int *ib = (int *)b;
  return *ia - *ib;
}

int main() {
  // Create an array of random integers
  int n = 10;
  int arr[n];
  for (int i = 0; i < n; i++) {
    arr[i] = rand() % 100;
    printf("Original array element %d: %d\n", i, arr[i]);
  }

  // Sort the array using qsort() with our custom comparator
  qsort(arr, n, sizeof(int), compare_ints);

  // Print the sorted array
  printf("\nSorted array:\n");
  for (int i = 0; i < n; i++) {
    printf("Sorted array element %d: %d\n", i, arr[i]);
  }

  // Now, let's take a closer look at the qsort() function.
  // It has four parameters:
  // 1. The array to be sorted
  // 2. The number of elements in the array
  // 3. The size of each element in the array (in bytes)
  // 4. A pointer to a comparator function

  // The comparator function takes two pointers to elements in the array as arguments and returns an integer.
  // The return value indicates the relative order of the two elements:
  // - If the return value is less than 0, the first element is considered to be less than the second element.
  // - If the return value is greater than 0, the first element is considered to be greater than the second element.
  // - If the return value is equal to 0, the two elements are considered to be equal.

  // In our custom comparator function, we simply subtract the values of the two integers being compared.
  // This will result in a negative number if the first integer is less than the second integer, a positive number if the first integer is greater than the second integer, and 0 if the two integers are equal.

  // By passing our custom comparator function to qsort(), we can sort the array in any custom order we want.
  // For example, we could sort the array in descending order by negating the return value of our comparator function.

  // Try modifying the comparator function to sort the array in different orders and see the results.
  // Experiment with different sorting algorithms and data types to get a better understanding of how sorting works.

  return 0;
}