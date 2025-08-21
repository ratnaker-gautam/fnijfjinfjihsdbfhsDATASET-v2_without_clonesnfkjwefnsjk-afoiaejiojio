//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define ASCENDING 1
#define DESCENDING 0

// Function to compare two integers
int compare(const void *a, const void *b) {
  int *ia = (int *)a;
  int *ib = (int *)b;
  return *ia - *ib;
}

// Function to sort an array of integers
void sort(int *array, int size, int order) {
  int (*cmp)(const void *, const void *);
  switch (order) {
  case ASCENDING:
    cmp = &compare;
    break;
  case DESCENDING:
    cmp = &compare;
    break;
  default:
    fprintf(stderr, "Invalid order: %d\n", order);
    exit(1);
  }
  qsort(array, size, sizeof(int), cmp);
}

// Function to print an array of integers
void print_array(int *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

int main() {
  int array[] = {5, 3, 1, 2, 4};
  int size = sizeof(array) / sizeof(array[0]);

  // Sort the array in ascending order
  sort(array, size, ASCENDING);

  // Print the sorted array
  print_array(array, size);

  // Sort the array in descending order
  sort(array, size, DESCENDING);

  // Print the sorted array
  print_array(array, size);

  return 0;
}