//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define the size of the array
#define SIZE 10

// Function to find the minimum element in an array
int findMin(int arr[], int size) {
  int min = arr[0];

  for (int i = 1; i < size; i++) {
    if (arr[i] < min) {
      min = arr[i];
    }
  }

  return min;
}

// Function to find the maximum element in an array
int findMax(int arr[], int size) {
  int max = arr[0];

  for (int i = 1; i < size; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }

  return max;
}

// Function to find the average of an array
float findAvg(int arr[], int size) {
  int sum = 0;

  for (int i = 0; i < size; i++) {
    sum += arr[i];
  }

  return (float)sum / size;
}

// Function to print an array
void printArray(int arr[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }

  printf("\n");
}

// Main function
int main() {
  // Initialize the array
  int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  // Print the original array
  printf("Original array: ");
  printArray(arr, SIZE);

  // Find the minimum element in the array
  int min = findMin(arr, SIZE);

  // Find the maximum element in the array
  int max = findMax(arr, SIZE);

  // Find the average of the array
  float avg = findAvg(arr, SIZE);

  // Print the results
  printf("Minimum element: %d\n", min);
  printf("Maximum element: %d\n", max);
  printf("Average: %.2f\n", avg);

  return 0;
}