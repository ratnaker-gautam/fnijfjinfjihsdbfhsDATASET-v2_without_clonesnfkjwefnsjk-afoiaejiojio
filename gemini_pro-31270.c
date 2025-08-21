//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define ARRAY_SIZE 10000

int main() {
  // Initialize an array of random numbers
  int numbers[ARRAY_SIZE];
  srand(time(NULL));
  for (int i = 0; i < ARRAY_SIZE; i++) {
    numbers[i] = rand() % 1000;
  }

  // Calculate the sum of the numbers in the array
  int sum = 0;
  for (int i = 0; i < ARRAY_SIZE; i++) {
    sum += numbers[i];
  }

  // Calculate the average of the numbers in the array
  double average = (double)sum / ARRAY_SIZE;

  // Calculate the standard deviation of the numbers in the array
  double stddev = 0;
  for (int i = 0; i < ARRAY_SIZE; i++) {
    stddev += pow((numbers[i] - average), 2);
  }
  stddev = sqrt(stddev / ARRAY_SIZE);

  // Calculate the minimum and maximum values in the array
  int min = numbers[0];
  int max = numbers[0];
  for (int i = 1; i < ARRAY_SIZE; i++) {
    if (numbers[i] < min) {
      min = numbers[i];
    } else if (numbers[i] > max) {
      max = numbers[i];
    }
  }

  // Print the results to the console
  printf("Sum: %d\n", sum);
  printf("Average: %.2f\n", average);
  printf("Standard deviation: %.2f\n", stddev);
  printf("Minimum: %d\n", min);
  printf("Maximum: %d\n", max);

  return 0;
}