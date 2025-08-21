//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <string.h>

// Custom comparator for sorting strings based on their length
int compare_length(const void *a, const void *b) {
  const char *str1 = *(const char **)a;
  const char *str2 = *(const char **)b;
  return strlen(str1) - strlen(str2);
}

int main() {
  // Initialize an array of strings
  char *strings[] = {"Hello", "World", "This", "Is", "A", "Sorting", "Example"};

  // Get the number of strings
  int num_strings = sizeof(strings) / sizeof(char *);

  // Sort the strings using the custom comparator
  qsort(strings, num_strings, sizeof(char *), compare_length);

  // Print the sorted strings
  printf("Sorted strings based on length:\n");
  for (int i = 0; i < num_strings; i++) {
    printf("%s\n", strings[i]);
  }

  // Custom comparator for sorting integers in descending order
  int compare_desc(const void *a, const void *b) {
    const int *num1 = a;
    const int *num2 = b;
    return *num2 - *num1;
  }

  // Initialize an array of integers
  int numbers[] = {5, 3, 7, 1, 4, 6, 2};

  // Get the number of integers
  int num_numbers = sizeof(numbers) / sizeof(int);

  // Sort the integers using the custom comparator
  qsort(numbers, num_numbers, sizeof(int), compare_desc);

  // Print the sorted integers
  printf("\nSorted integers in descending order:\n");
  for (int i = 0; i < num_numbers; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n");

  return 0;
}