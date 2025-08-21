//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to initialize the array with random numbers
void initialize_array(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    arr[i] = random_number(1, 100);
  }
}

// Function to find the maximum element in the array
int find_max(int *arr, int size) {
  int max = arr[0];
  for (int i = 1; i < size; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

// Function to find the minimum element in the array
int find_min(int *arr, int size) {
  int min = arr[0];
  for (int i = 1; i < size; i++) {
    if (arr[i] < min) {
      min = arr[i];
    }
  }
  return min;
}

// Function to find the average of the elements in the array
double find_average(int *arr, int size) {
  double sum = 0;
  for (int i = 0; i < size; i++) {
    sum += arr[i];
  }
  return sum / size;
}

// Function to print the array
void print_array(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Declare the array
  int arr[1000];

  // Initialize the array with random numbers
  initialize_array(arr, 1000);

  // Print the original array
  printf("Original array:\n");
  print_array(arr, 1000);

  // Find the maximum element in the array
  int max = find_max(arr, 1000);

  // Find the minimum element in the array
  int min = find_min(arr, 1000);

  // Find the average of the elements in the array
  double average = find_average(arr, 1000);

  // Print the results
  printf("\nMaximum element: %d\n", max);
  printf("Minimum element: %d\n", min);
  printf("Average: %.2lf\n", average);

  return 0;
}