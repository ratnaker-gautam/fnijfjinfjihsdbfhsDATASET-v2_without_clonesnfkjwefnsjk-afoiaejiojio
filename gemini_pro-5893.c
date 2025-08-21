//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the array size
#define SIZE 100

// Define the search key
#define KEY 50

// Define the number of iterations
#define ITERATIONS 1000000

// Define the search function
int search(int *arr, int size, int key) {
  for (int i = 0; i < size; i++) {
    if (arr[i] == key) {
      return i;
    }
  }
  return -1;
}

// Define the main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the array
  int arr[SIZE];
  for (int i = 0; i < SIZE; i++) {
    arr[i] = rand() % 100;
  }

  // Perform the search
  int index = search(arr, SIZE, KEY);

  // Print the result
  if (index != -1) {
    printf("The key was found at index %d\n", index);
  } else {
    printf("The key was not found\n");
  }

  // Calculate the average number of iterations
  int totalIterations = 0;
  for (int i = 0; i < ITERATIONS; i++) {
    totalIterations += search(arr, SIZE, KEY);
  }
  double averageIterations = (double)totalIterations / ITERATIONS;

  // Print the average number of iterations
  printf("The average number of iterations is %f\n", averageIterations);

  return 0;
}