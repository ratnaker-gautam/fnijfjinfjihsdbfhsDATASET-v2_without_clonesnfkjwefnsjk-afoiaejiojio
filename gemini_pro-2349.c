//GEMINI-pro DATASET v1.0 Category: Educational ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 100

// Define the range of random numbers
#define MIN_VALUE 0
#define MAX_VALUE 100

// Define the number of elements to be generated
#define NUM_ELEMENTS 20

// Generate a random number within the specified range
int generateRandomNumber(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Populate the array with random numbers
void populateArray(int* arr, int size) {
  for (int i = 0; i < size; i++) {
    arr[i] = generateRandomNumber(MIN_VALUE, MAX_VALUE);
  }
}

// Print the array to the console
void printArray(int* arr, int size) {
  printf("[");
  for (int i = 0; i < size; i++) {
    printf("%d, ", arr[i]);
  }
  printf("]\n");
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array to store the random numbers
  int arr[MAX_SIZE];

  // Populate the array with random numbers
  populateArray(arr, NUM_ELEMENTS);

  // Print the array to the console
  printArray(arr, NUM_ELEMENTS);

  return 0;
}