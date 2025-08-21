//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of elements in the array
#define ARRAY_SIZE 10

// Define the maximum value for the random numbers
#define MAX_VALUE 100

// Generate a random number between 0 and MAX_VALUE
int generate_random_number() {
  return rand() % MAX_VALUE;
}

// Fill the array with random numbers
void fill_array(int *array, int size) {
  for (int i = 0; i < size; i++) {
    array[i] = generate_random_number();
  }
}

// Print the array
void print_array(int *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Calculate the sum of the elements in the array
int sum_array(int *array, int size) {
  int sum = 0;
  for (int i = 0; i < size; i++) {
    sum += array[i];
  }
  return sum;
}

// Calculate the average of the elements in the array
float average_array(int *array, int size) {
  float average = (float)sum_array(array, size) / size;
  return average;
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Create an array of integers
  int array[ARRAY_SIZE];

  // Fill the array with random numbers
  fill_array(array, ARRAY_SIZE);

  // Print the array
  printf("The array is: ");
  print_array(array, ARRAY_SIZE);

  // Calculate the sum of the elements in the array
  int sum = sum_array(array, ARRAY_SIZE);
  printf("The sum of the elements in the array is: %d\n", sum);

  // Calculate the average of the elements in the array
  float average = average_array(array, ARRAY_SIZE);
  printf("The average of the elements in the array is: %.2f\n", average);

  return 0;
}