//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Define a custom sorting function
int custom_sort(const void *a, const void *b) {
  char *str_a = (char *)a;
  char *str_b = (char *)b;
  int len_a = strlen(str_a);
  int len_b = strlen(str_b);
  int result = 0;

  // Check if one of the strings is empty
  if (len_a == 0 || len_b == 0) {
    return len_a - len_b;
  }

  // Check if the strings are the same length
  if (len_a == len_b) {
    return strcmp(str_a, str_b);
  }

  // One string is longer than the other, so we can
  //  just return the length of the longer string
  return len_a - len_b;
}

int main() {
  // Declare an array of strings
  char strings[5][MAX_LENGTH];

  // Initialize the array with some random strings
  for (int i = 0; i < 5; i++) {
    strings[i][0] = 'A' + (rand() % 26);
    for (int j = 1; j < MAX_LENGTH; j++) {
      strings[i][j] = 'a' + (rand() % 26);
    }
  }

  // Sort the array of strings using custom_sort
  qsort(strings, 5, sizeof(char[MAX_LENGTH]), custom_sort);

  // Print the sorted array of strings
  for (int i = 0; i < 5; i++) {
    printf("%s\n", strings[i]);
  }

  return 0;
}