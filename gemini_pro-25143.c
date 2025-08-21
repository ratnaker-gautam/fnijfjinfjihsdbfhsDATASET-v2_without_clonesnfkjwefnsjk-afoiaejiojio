//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Define some variables
  int n = 100;  // Number of data points
  double x[n];  // Array of data points
  double y[n];  // Array of corresponding responses
  double mean_x, mean_y;  // Mean of x and y
  double sd_x, sd_y;  // Standard deviation of x and y
  double corr;  // Correlation between x and y

  // Generate some random data
  for (int i = 0; i < n; i++) {
    x[i] = (double)rand() / RAND_MAX;
    y[i] = (double)rand() / RAND_MAX;
  }

  // Calculate the mean of x and y
  mean_x = 0;
  mean_y = 0;
  for (int i = 0; i < n; i++) {
    mean_x += x[i];
    mean_y += y[i];
  }
  mean_x /= n;
  mean_y /= n;

  // Calculate the standard deviation of x and y
  sd_x = 0;
  sd_y = 0;
  for (int i = 0; i < n; i++) {
    sd_x += pow(x[i] - mean_x, 2);
    sd_y += pow(y[i] - mean_y, 2);
  }
  sd_x = sqrt(sd_x / (n - 1));
  sd_y = sqrt(sd_y / (n - 1));

  // Calculate the correlation between x and y
  corr = 0;
  for (int i = 0; i < n; i++) {
    corr += (x[i] - mean_x) * (y[i] - mean_y);
  }
  corr /= (n - 1) * sd_x * sd_y;

  // Print the results
  printf("Mean of x: %.2f\n", mean_x);
  printf("Mean of y: %.2f\n", mean_y);
  printf("Standard deviation of x: %.2f\n", sd_x);
  printf("Standard deviation of y: %.2f\n", sd_y);
  printf("Correlation between x and y: %.2f\n", corr);

  return 0;
}