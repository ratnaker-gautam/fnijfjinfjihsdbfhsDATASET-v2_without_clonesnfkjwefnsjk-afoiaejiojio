//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000

// Function to generate random numbers
void generate_random_array(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    arr[i] = rand() % MAX_VALUE;
  }
}

// Function to perform bucket sort
void bucket_sort(int *arr, int size) {
  // Create buckets
  int buckets[MAX_VALUE];
  for (int i = 0; i < MAX_VALUE; i++) {
    buckets[i] = 0;
  }

  // Count the number of elements in each bucket
  for (int i = 0; i < size; i++) {
    buckets[arr[i]]++;
  }

  // Sort the elements in each bucket
  for (int i = 0; i < MAX_VALUE; i++) {
    while (buckets[i] > 0) {
      for (int j = 0; j < size; j++) {
        if (arr[j] == i) {
          printf("%d ", arr[j]);
          buckets[i]--;
        }
      }
    }
  }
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

  // Create an array of random numbers
  int arr[MAX_SIZE];
  generate_random_array(arr, MAX_SIZE);

  // Sort the array using bucket sort
  bucket_sort(arr, MAX_SIZE);

  // Print the sorted array
  printf("Sorted array: ");
  print_array(arr, MAX_SIZE);

  return 0;
}