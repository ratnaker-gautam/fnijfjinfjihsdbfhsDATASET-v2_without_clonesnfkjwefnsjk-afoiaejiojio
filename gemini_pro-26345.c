//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the mean of an array of strings
double mean(char **arr, int n) {
  int sum = 0;
  for (int i = 0; i < n; i++) {
    sum += strlen(arr[i]);
  }
  return (double)sum / n;
}

// Function to calculate the standard deviation of an array of strings
double stddev(char **arr, int n) {
  double mu = mean(arr, n);
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += (strlen(arr[i]) - mu) * (strlen(arr[i]) - mu);
  }
  return sqrt(sum / n);
}

// Function to calculate the median of an array of strings
char *median(char **arr, int n) {
  qsort(arr, n, sizeof(char *), strcmp);
  if (n % 2 == 0) {
    return arr[n / 2 - 1];
  } else {
    return arr[n / 2];
  }
}

// Function to calculate the mode of an array of strings
char *mode(char **arr, int n) {
  int max_count = 0;
  char *mode = NULL;
  for (int i = 0; i < n; i++) {
    int count = 0;
    for (int j = 0; j < n; j++) {
      if (strcmp(arr[i], arr[j]) == 0) {
        count++;
      }
    }
    if (count > max_count) {
      max_count = count;
      mode = arr[i];
    }
  }
  return mode;
}

// Function to print the statistical summary of an array of strings
void print_summary(char **arr, int n) {
  printf("Mean: %.2f\n", mean(arr, n));
  printf("Standard deviation: %.2f\n", stddev(arr, n));
  printf("Median: %s\n", median(arr, n));
  printf("Mode: %s\n", mode(arr, n));
}

int main() {
  // Create an array of strings
  char *arr[] = {"Hello", "World", "This", "Is",
                  "A", "Test", "Of", "String", "Manipulation"};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Print the statistical summary of the array
  print_summary(arr, n);

  return 0;
}