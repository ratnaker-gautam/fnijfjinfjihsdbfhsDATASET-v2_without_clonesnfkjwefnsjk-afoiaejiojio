//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Comparator for sorting strings in ascending order
int compareStrings(const void *a, const void *b) {
  const char **strA = (const char **)a;
  const char **strB = (const char **)b;
  return strcmp(*strA, *strB);
}

// Comparator for sorting integers in descending order
int compareIntegers(const void *a, const void *b) {
  const int *intA = (const int *)a;
  const int *intB = (const int *)b;
  return *intB - *intA;
}

// Function to print an array of strings
void printStringArray(const char **array, size_t size) {
  printf("[");
  for (size_t i = 0; i < size; i++) {
    printf("%s", array[i]);
    if (i < size - 1) {
      printf(", ");
    }
  }
  printf("]\n");
}

// Function to print an array of integers
void printIntegerArray(const int *array, size_t size) {
  printf("[");
  for (size_t i = 0; i < size; i++) {
    printf("%d", array[i]);
    if (i < size - 1) {
      printf(", ");
    }
  }
  printf("]\n");
}

int main() {
  // Sort an array of strings in ascending order
  const char *strings[] = {"apple", "banana", "cherry", "dog", "elephant"};
  size_t numStrings = sizeof(strings) / sizeof(strings[0]);
  qsort(strings, numStrings, sizeof(char *), compareStrings);
  printStringArray(strings, numStrings);

  // Sort an array of integers in descending order
  int integers[] = {10, 20, 30, 40, 50};
  size_t numIntegers = sizeof(integers) / sizeof(integers[0]);
  qsort(integers, numIntegers, sizeof(int), compareIntegers);
  printIntegerArray(integers, numIntegers);

  return 0;
}