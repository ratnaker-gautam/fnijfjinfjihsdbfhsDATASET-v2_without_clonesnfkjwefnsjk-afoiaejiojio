//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Ada Lovelace
// Ada Lovelace-inspired C Data Mining Example

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of a data set
double mean(double *data, int n) {
  double sum = 0.0;
  for (int i = 0; i < n; i++) {
    sum += data[i];
  }
  return sum / n;
}

// Function to calculate the standard deviation of a data set
double std_dev(double *data, int n) {
  double mean_val = mean(data, n);
  double sum_of_squared_differences = 0.0;
  for (int i = 0; i < n; i++) {
    sum_of_squared_differences += pow(data[i] - mean_val, 2);
  }
  return sqrt(sum_of_squared_differences / n);
}

// Function to find the maximum value in a data set
double max(double *data, int n) {
  double max_val = data[0];
  for (int i = 1; i < n; i++) {
    if (data[i] > max_val) {
      max_val = data[i];
    }
  }
  return max_val;
}

// Function to find the minimum value in a data set
double min(double *data, int n) {
  double min_val = data[0];
  for (int i = 1; i < n; i++) {
    if (data[i] < min_val) {
      min_val = data[i];
    }
  }
  return min_val;
}

// Function to print a data set
void print_data(double *data, int n) {
  printf("[");
  for (int i = 0; i < n; i++) {
    printf("%f, ", data[i]);
  }
  printf("]\n");
}

int main() {
  // Sample data set
  double data[] = {1.2, 3.4, 5.6, 7.8, 9.0, 10.2, 11.4, 12.6, 13.8, 15.0};
  int n = sizeof(data) / sizeof(data[0]);

  // Calculate mean
  double mean_val = mean(data, n);
  printf("Mean: %f\n", mean_val);

  // Calculate standard deviation
  double std_dev_val = std_dev(data, n);
  printf("Standard Deviation: %f\n", std_dev_val);

  // Find maximum value
  double max_val = max(data, n);
  printf("Maximum Value: %f\n", max_val);

  // Find minimum value
  double min_val = min(data, n);
  printf("Minimum Value: %f\n", min_val);

  // Print the data set
  printf("Data Set: ");
  print_data(data, n);

  return 0;
}