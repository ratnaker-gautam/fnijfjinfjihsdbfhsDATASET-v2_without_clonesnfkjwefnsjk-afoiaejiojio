//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of elements in the array
#define NUM_ELEMENTS 10

// Define the maximum length of a string
#define MAX_STRING_LENGTH 20

// Declare the array of strings
char strings[NUM_ELEMENTS][MAX_STRING_LENGTH];

// Declare the function to compare two strings
int compare_strings(const void *a, const void *b) {
  // Cast the arguments to strings
  const char *s1 = (const char *)a;
  const char *s2 = (const char *)b;

  // Compare the strings
  return strcmp(s1, s2);
}

// Declare the main function
int main() {
  // Initialize the array of strings
  strcpy(strings[0], "Alpha");
  strcpy(strings[1], "Bravo");
  strcpy(strings[2], "Charlie");
  strcpy(strings[3], "Delta");
  strcpy(strings[4], "Echo");
  strcpy(strings[5], "Foxtrot");
  strcpy(strings[6], "Golf");
  strcpy(strings[7], "Hotel");
  strcpy(strings[8], "India");
  strcpy(strings[9], "Juliet");

  // Print the original array of strings
  printf("Original array of strings:\n");
  for (int i = 0; i < NUM_ELEMENTS; i++) {
    printf("%s\n", strings[i]);
  }

  // Sort the array of strings
  qsort(strings, NUM_ELEMENTS, sizeof(strings[0]), compare_strings);

  // Print the sorted array of strings
  printf("\nSorted array of strings:\n");
  for (int i = 0; i < NUM_ELEMENTS; i++) {
    printf("%s\n", strings[i]);
  }

  return 0;
}