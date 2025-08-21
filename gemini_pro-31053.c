//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the sentinel value
#define SENTINEL -1

// Function to search for a value in an array using a modified linear search algorithm
int modified_linear_search(int arr[], int size, int value) {
  // Initialize the index to the first element in the array
  int index = 0;

  // Iterate over the array until the value is found or the end of the array is reached
  while (index < size && arr[index] != value) {
    // If the current element is not the value, move to the next element
    index++;
  }

  // If the value was found, return the index
  if (index < size) {
    return index;
  }

  // If the value was not found, return the sentinel value
  else {
    return SENTINEL;
  }
}

// Function to print the array
void print_array(int arr[], int size) {
  // Iterate over the array and print each element
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }

  // Print a newline character
  printf("\n");
}

// Function to test the modified linear search algorithm
void test_modified_linear_search() {
  // Create an array of integers
  int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};

  // Get the size of the array
  int size = sizeof(arr) / sizeof(arr[0]);

  // Print the original array
  printf("Original array:\n");
  print_array(arr, size);

  // Search for a value in the array
  int value = 13;
  int index = modified_linear_search(arr, size, value);

  // Print the search result
  if (index != SENTINEL) {
    printf("Value %d found at index %d\n", value, index);
  } else {
    printf("Value %d not found\n", value);
  }
}

// Main function
int main() {
  // Test the modified linear search algorithm
  test_modified_linear_search();

  return 0;
}