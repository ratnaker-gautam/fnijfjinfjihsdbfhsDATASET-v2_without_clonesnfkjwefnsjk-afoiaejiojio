//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Function to compare two integers
int compare_ints(const void *a, const void *b) {
  int *ia = (int *)a;
  int *ib = (int *)b;
  return *ia - *ib;
}

// Function to compare two strings
int compare_strs(const void *a, const void *b) {
  char **sa = (char **)a;
  char **sb = (char **)b;
  return strcmp(*sa, *sb);
}

// Function to print an array of integers
void print_int_array(int *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Function to print an array of strings
void print_str_array(char **array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%s ", array[i]);
  }
  printf("\n");
}

int main() {
  // Create an array of integers
  int int_array[] = {5, 3, 1, 2, 4};
  int int_size = sizeof(int_array) / sizeof(int_array[0]);

  // Create an array of strings
  char *str_array[] = {"apple", "banana", "cherry", "dog", "elephant"};
  int str_size = sizeof(str_array) / sizeof(str_array[0]);

  // Sort the array of integers
  qsort(int_array, int_size, sizeof(int), compare_ints);

  // Sort the array of strings
  qsort(str_array, str_size, sizeof(char *), compare_strs);

  // Print the sorted arrays
  printf("Sorted integer array: ");
  print_int_array(int_array, int_size);

  printf("Sorted string array: ");
  print_str_array(str_array, str_size);

  return 0;
}