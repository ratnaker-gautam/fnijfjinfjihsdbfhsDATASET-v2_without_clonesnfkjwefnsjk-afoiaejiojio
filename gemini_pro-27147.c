//GEMINI-pro DATASET v1.0 Category: Educational ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the number of elements to generate
#define NUM_ELEMENTS 10

// Define the range of the random numbers
#define MIN_VALUE 0
#define MAX_VALUE 100

// Function to generate a random number
int generate_random_number() {
  return MIN_VALUE + (rand() % (MAX_VALUE - MIN_VALUE + 1));
}

// Function to print the array
void print_array(int array[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Function to sort the array in ascending order
void sort_array(int array[], int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = i + 1; j < size; j++) {
      if (array[i] > array[j]) {
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
      }
    }
  }
}

// Function to find the median of the array
int find_median(int array[], int size) {
  sort_array(array, size);

  if (size % 2 == 0) {
    return (array[size / 2] + array[size / 2 - 1]) / 2;
  } else {
    return array[size / 2];
  }
}

// Function to find the mode of the array
int find_mode(int array[], int size) {
  int max_count = 0;
  int mode = 0;

  for (int i = 0; i < size; i++) {
    int count = 0;

    for (int j = 0; j < size; j++) {
      if (array[i] == array[j]) {
        count++;
      }
    }

    if (count > max_count) {
      max_count = count;
      mode = array[i];
    }
  }

  return mode;
}

// Function to find the mean of the array
float find_mean(int array[], int size) {
  int sum = 0;

  for (int i = 0; i < size; i++) {
    sum += array[i];
  }

  return (float)sum / size;
}

// Function to find the standard deviation of the array
float find_standard_deviation(int array[], int size) {
  float mean = find_mean(array, size);
  float sum_of_squares = 0;

  for (int i = 0; i < size; i++) {
    sum_of_squares += pow((array[i] - mean), 2);
  }

  return sqrt(sum_of_squares / size);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create an array of random numbers
  int array[MAX_SIZE];

  for (int i = 0; i < NUM_ELEMENTS; i++) {
    array[i] = generate_random_number();
  }

  // Print the original array
  printf("Original array: ");
  print_array(array, NUM_ELEMENTS);

  // Sort the array
  sort_array(array, NUM_ELEMENTS);

  // Print the sorted array
  printf("Sorted array: ");
  print_array(array, NUM_ELEMENTS);

  // Find the median of the array
  int median = find_median(array, NUM_ELEMENTS);

  // Print the median
  printf("Median: %d\n", median);

  // Find the mode of the array
  int mode = find_mode(array, NUM_ELEMENTS);

  // Print the mode
  printf("Mode: %d\n", mode);

  // Find the mean of the array
  float mean = find_mean(array, NUM_ELEMENTS);

  // Print the mean
  printf("Mean: %.2f\n", mean);

  // Find the standard deviation of the array
  float standard_deviation = find_standard_deviation(array, NUM_ELEMENTS);

  // Print the standard deviation
  printf("Standard deviation: %.2f\n", standard_deviation);

  return 0;
}