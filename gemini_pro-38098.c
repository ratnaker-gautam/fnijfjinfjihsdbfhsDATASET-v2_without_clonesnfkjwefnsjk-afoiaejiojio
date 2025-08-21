//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random numbers
int random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to calculate the average of an array
double calculate_average(int* arr, int size) {
  double sum = 0;
  for (int i = 0; i < size; i++) {
    sum += arr[i];
  }
  return sum / size;
}

// Function to find the maximum element in an array
int find_max(int* arr, int size) {
  int max = arr[0];
  for (int i = 1; i < size; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

// Function to find the minimum element in an array
int find_min(int* arr, int size) {
  int min = arr[0];
  for (int i = 1; i < size; i++) {
    if (arr[i] < min) {
      min = arr[i];
    }
  }
  return min;
}

// Function to sort an array in ascending order
void sort_array(int* arr, int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = i + 1; j < size; j++) {
      if (arr[i] > arr[j]) {
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

// Function to print an array
void print_array(int* arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Initialize random seed
  srand(time(NULL));

  // Create an array of 100 random numbers
  int arr[100];
  for (int i = 0; i < 100; i++) {
    arr[i] = random_number(0, 100);
  }

  // Print the original array
  printf("Original array:\n");
  print_array(arr, 100);

  // Calculate the average of the array
  double avg = calculate_average(arr, 100);
  printf("Average: %f\n", avg);

  // Find the maximum element in the array
  int max = find_max(arr, 100);
  printf("Maximum: %d\n", max);

  // Find the minimum element in the array
  int min = find_min(arr, 100);
  printf("Minimum: %d\n", min);

  // Sort the array in ascending order
  sort_array(arr, 100);

  // Print the sorted array
  printf("Sorted array:\n");
  print_array(arr, 100);

  return 0;
}