//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Define comparators for different data types
int int_comparator(const void *a, const void *b) {
  int *ia = (int *)a;
  int *ib = (int *)b;
  return *ia - *ib;
}

int float_comparator(const void *a, const void *b) {
  float *fa = (float *)a;
  float *fb = (float *)b;
  return *fa - *fb;
}

char *string_comparator(const void *a, const void *b) {
  char **sa = (char **)a;
  char **sb = (char **)b;
  return strcmp(*sa, *sb);
}

// Generic sort function
void sort(void *array, size_t n, size_t element_size, int (*compare)(const void *, const void *)) {
  qsort(array, n, element_size, compare);
}

// Example usage
int main() {
  // Array of integers
  int ints[] = {5, 3, 1, 7, 2, 4, 6};
  size_t n_ints = sizeof(ints) / sizeof(ints[0]);
  sort(ints, n_ints, sizeof(int), int_comparator);

  // Array of floats
  float floats[] = {1.2, 3.4, 5.6, 7.8, 9.0};
  size_t n_floats = sizeof(floats) / sizeof(floats[0]);
  sort(floats, n_floats, sizeof(float), float_comparator);

  // Array of strings
  char *strings[] = {"apple", "banana", "cherry", "dog", "elephant"};
  size_t n_strings = sizeof(strings) / sizeof(strings[0]);
  sort(strings, n_strings, sizeof(char *), string_comparator);

  // Print sorted arrays
  for (size_t i = 0; i < n_ints; i++) {
    printf("%d ", ints[i]);
  }
  printf("\n");

  for (size_t i = 0; i < n_floats; i++) {
    printf("%f ", floats[i]);
  }
  printf("\n");

  for (size_t i = 0; i < n_strings; i++) {
    printf("%s ", strings[i]);
  }
  printf("\n");

  return 0;
}