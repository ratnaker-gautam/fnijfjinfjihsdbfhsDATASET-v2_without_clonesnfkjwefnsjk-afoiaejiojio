//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 1000000

// Define the structure of the element in the array
typedef struct {
  int value;
  int index;
} Element;

// Define the comparison function for the elements in the array
int compare(const void *a, const void *b) {
  Element *e1 = (Element *)a;
  Element *e2 = (Element *)b;
  return e1->value - e2->value;
}

// Define the function to find the median of the array
double median(int *array, int size) {
  // Sort the array
  qsort(array, size, sizeof(int), compare);

  // If the size of the array is odd, return the middle element
  if (size % 2 == 1) {
    return array[size / 2];
  }

  // If the size of the array is even, return the average of the two middle elements
  else {
    return (array[size / 2] + array[size / 2 - 1]) / 2.0;
  }
}

// Define the function to find the standard deviation of the array
double standard_deviation(int *array, int size) {
  // Calculate the mean of the array
  double mean = 0;
  for (int i = 0; i < size; i++) {
    mean += array[i];
  }
  mean /= size;

  // Calculate the variance of the array
  double variance = 0;
  for (int i = 0; i < size; i++) {
    variance += pow(array[i] - mean, 2);
  }
  variance /= size;

  // Calculate the standard deviation of the array
  return sqrt(variance);
}

// Define the function to find the maximum value of the array
int max_value(int *array, int size) {
  int max = array[0];
  for (int i = 1; i < size; i++) {
    if (array[i] > max) {
      max = array[i];
    }
  }
  return max;
}

// Define the function to find the minimum value of the array
int min_value(int *array, int size) {
  int min = array[0];
  for (int i = 1; i < size; i++) {
    if (array[i] < min) {
      min = array[i];
    }
  }
  return min;
}

// Define the function to find the range of the array
int range(int *array, int size) {
  int max = max_value(array, size);
  int min = min_value(array, size);
  return max - min;
}

// Define the function to find the interquartile range of the array
double interquartile_range(int *array, int size) {
  // Sort the array
  qsort(array, size, sizeof(int), compare);

  // Calculate the first quartile
  double q1 = median(array, size / 2);

  // Calculate the third quartile
  double q3 = median(array + size / 2, size / 2);

  // Calculate the interquartile range
  return q3 - q1;
}

// Define the function to find the mean absolute deviation of the array
double mean_absolute_deviation(int *array, int size) {
  // Calculate the mean of the array
  double mean = 0;
  for (int i = 0; i < size; i++) {
    mean += array[i];
  }
  mean /= size;

  // Calculate the mean absolute deviation of the array
  double mad = 0;
  for (int i = 0; i < size; i++) {
    mad += fabs(array[i] - mean);
  }
  mad /= size;

  return mad;
}

// Define the function to find the mode of the array
int mode(int *array, int size) {
  // Create a hash table to store the frequency of each element in the array
  int *hash_table = (int *)malloc(sizeof(int) * MAX_SIZE);
  memset(hash_table, 0, sizeof(int) * MAX_SIZE);

  // Count the frequency of each element in the array
  for (int i = 0; i < size; i++) {
    hash_table[array[i]]++;
  }

  // Find the element with the highest frequency
  int mode = 0;
  int max_frequency = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    if (hash_table[i] > max_frequency) {
      mode = i;
      max_frequency = hash_table[i];
    }
  }

  // Free the memory allocated to the hash table
  free(hash_table);

  return mode;
}

// Define the function to print the statistics of the array
void print_statistics(int *array, int size) {
  printf("Median: %.2f\n", median(array, size));
  printf("Standard deviation: %.2f\n", standard_deviation(array, size));
  printf("Maximum value: %d\n", max_value(array, size));
  printf("Minimum value: %d\n", min_value(array, size));
  printf("Range: %d\n", range(array, size));
  printf("Interquartile range: %.2f\n", interquartile_range(array, size));
  printf("Mean absolute deviation: %.2f\n", mean_absolute_deviation(array, size));
  printf("Mode: %d\n", mode(array, size));
}

// Define the main function
int main() {
  // Create an array of integers
  int array[MAX_SIZE];

  // Initialize the array with random integers
  for (int i = 0; i < MAX_SIZE; i++) {
    array[i] = rand() % 1000;
  }

  // Print the statistics of the array
  print_statistics(array, MAX_SIZE);

  return 0;
}