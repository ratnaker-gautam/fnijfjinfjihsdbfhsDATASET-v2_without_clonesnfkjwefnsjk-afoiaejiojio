//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: shape shifting
// The night sky was aflame with stars, casting an ethereal glow on the forest below. As the moon emerged from the horizon, casting its silvery light upon the scene, a lone wolf howled in the distance.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements in the array.
#define MAX_SIZE 100

// Define the search key.
#define SEARCH_KEY 50

// Declare the array of integers.
int array[MAX_SIZE];

// Declare the function to generate random numbers.
void generateRandomNumbers(int *array, int size);

// Declare the function to search for a number in the array using linear search.
int linearSearch(int *array, int size, int key);

// Declare the function to search for a number in the array using binary search.
int binarySearch(int *array, int size, int key);

// Declare the function to print the array.
void printArray(int *array, int size);

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate random numbers for the array.
  generateRandomNumbers(array, MAX_SIZE);

  // Print the array.
  printf("The array is: ");
  printArray(array, MAX_SIZE);

  // Search for the number using linear search.
  int result = linearSearch(array, MAX_SIZE, SEARCH_KEY);
  if (result == -1) {
    printf("The number %d is not found in the array.\n", SEARCH_KEY);
  } else {
    printf("The number %d is found at index %d.\n", SEARCH_KEY, result);
  }

  // Search for the number using binary search.
  result = binarySearch(array, MAX_SIZE, SEARCH_KEY);
  if (result == -1) {
    printf("The number %d is not found in the array.\n", SEARCH_KEY);
  } else {
    printf("The number %d is found at index %d.\n", SEARCH_KEY, result);
  }

  return 0;
}

void generateRandomNumbers(int *array, int size) {
  for (int i = 0; i < size; i++) {
    array[i] = rand() % 100;
  }
}

int linearSearch(int *array, int size, int key) {
  for (int i = 0; i < size; i++) {
    if (array[i] == key) {
      return i;
    }
  }

  return -1;
}

int binarySearch(int *array, int size, int key) {
  int low = 0;
  int high = size - 1;

  while (low <= high) {
    int mid = (low + high) / 2;

    if (array[mid] == key) {
      return mid;
    } else if (array[mid] < key) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return -1;
}

void printArray(int *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }

  printf("\n");
}