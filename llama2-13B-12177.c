//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INT 2147483647
#define MIN_INT -2147483648

// Function to calculate the mean of an array of integers
float mean(int arr[], int size) {
  int sum = 0;
  for (int i = 0; i < size; i++) {
    sum += arr[i];
  }
  return (float)sum / size;
}

// Function to calculate the standard deviation of an array of integers
float stddev(int arr[], int size) {
  int sum = 0;
  for (int i = 0; i < size; i++) {
    sum += pow(arr[i] - mean(arr, size), 2);
  }
  return sqrt(sum / (size - 1));
}

// Function to generate a random integer between two values
int random_int(int min, int max) {
  return min + (rand() % (max - min + 1));
}

int main() {
  int arr[100];
  int i;
  int size = 0;

  // Generate a random array of integers between -100 and 100
  for (i = 0; i < 100; i++) {
    arr[i] = random_int(-100, 100);
    size++;
  }

  // Calculate the mean and standard deviation of the array
  float mean_value = mean(arr, size);
  float stddev_value = stddev(arr, size);

  // Print the results
  printf("Mean: %.2f\n", mean_value);
  printf("Standard Deviation: %.2f\n", stddev_value);

  return 0;
}