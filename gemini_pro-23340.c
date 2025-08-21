//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of elements in the array
#define NUM_ELEMENTS 10

// Define the maximum value for the elements in the array
#define MAX_VALUE 100

// Define the number of times to run the experiment
#define NUM_EXPERIMENTS 1000

// Define the function to generate a random number between 0 and MAX_VALUE
int generate_random_number() {
  return rand() % (MAX_VALUE + 1);
}

// Define the function to calculate the average of an array of numbers
double calculate_average(int *array, int num_elements) {
  double sum = 0.0;
  for (int i = 0; i < num_elements; i++) {
    sum += array[i];
  }
  return sum / num_elements;
}

// Define the function to run the experiment
void run_experiment() {
  // Create an array of numbers
  int array[NUM_ELEMENTS];

  // Generate random numbers for the array
  for (int i = 0; i < NUM_ELEMENTS; i++) {
    array[i] = generate_random_number();
  }

  // Calculate the average of the array
  double average = calculate_average(array, NUM_ELEMENTS);

  // Print the average
  printf("The average is: %f\n", average);
}

// Define the main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Run the experiment multiple times
  for (int i = 0; i < NUM_EXPERIMENTS; i++) {
    run_experiment();
  }

  return 0;
}