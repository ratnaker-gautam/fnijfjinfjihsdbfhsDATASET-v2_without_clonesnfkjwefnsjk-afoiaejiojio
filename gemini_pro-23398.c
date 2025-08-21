//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int num) {
  int fact = 1;
  for (int i = 1; i <= num; i++) {
    fact = fact * i;
  }
  return fact;
}

// Function to calculate the permutation of n objects taken r at a time
int permutation(int n, int r) {
  return factorial(n) / factorial(n - r);
}

// Function to calculate the combination of n objects taken r at a time
int combination(int n, int r) {
  return factorial(n) / (factorial(n - r) * factorial(r));
}

// Function to calculate the mean of an array of numbers
float mean(float *arr, int size) {
  float sum = 0;
  for (int i = 0; i < size; i++) {
    sum = sum + arr[i];
  }
  return sum / size;
}

// Function to calculate the variance of an array of numbers
float variance(float *arr, int size) {
  float mean_val = mean(arr, size);
  float sum_of_squares = 0;
  for (int i = 0; i < size; i++) {
    sum_of_squares = sum_of_squares + pow((arr[i] - mean_val), 2);
  }
  return sum_of_squares / (size - 1);
}

// Function to calculate the standard deviation of an array of numbers
float standard_deviation(float *arr, int size) {
  return sqrt(variance(arr, size));
}

// Function to calculate the median of an array of numbers
float median(float *arr, int size) {
  // Sort the array in ascending order
  for (int i = 0; i < size - 1; i++) {
    for (int j = i + 1; j < size; j++) {
      if (arr[i] > arr[j]) {
        float temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
  // Calculate the median
  if (size % 2 == 0) {
    return (arr[size / 2] + arr[size / 2 - 1]) / 2;
  } else {
    return arr[size / 2];
  }
}

// Function to calculate the covariance of two arrays of numbers
float covariance(float *arr1, float *arr2, int size) {
  float mean1 = mean(arr1, size);
  float mean2 = mean(arr2, size);
  float sum_of_products = 0;
  for (int i = 0; i < size; i++) {
    sum_of_products = sum_of_products + ((arr1[i] - mean1) * (arr2[i] - mean2));
  }
  return sum_of_products / (size - 1);
}

// Function to calculate the correlation coefficient of two arrays of numbers
float correlation_coefficient(float *arr1, float *arr2, int size) {
  float covariance_val = covariance(arr1, arr2, size);
  float std_dev1 = standard_deviation(arr1, size);
  float std_dev2 = standard_deviation(arr2, size);
  return covariance_val / (std_dev1 * std_dev2);
}

int main() {
  // Declare an array of numbers
  float arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Calculate the factorial of a number
  int num = 5;
  int fact = factorial(num);
  printf("The factorial of %d is %d\n", num, fact);

  // Calculate the permutation of n objects taken r at a time
  int n = 10;
  int r = 3;
  int perm = permutation(n, r);
  printf("The permutation of %d objects taken %d at a time is %d\n", n, r, perm);

  // Calculate the combination of n objects taken r at a time
  int comb = combination(n, r);
  printf("The combination of %d objects taken %d at a time is %d\n", n, r, comb);

  // Calculate the mean of an array of numbers
  float mean_val = mean(arr, size);
  printf("The mean of the array is %f\n", mean_val);

  // Calculate the variance of an array of numbers
  float variance_val = variance(arr, size);
  printf("The variance of the array is %f\n", variance_val);

  // Calculate the standard deviation of an array of numbers
  float std_dev = standard_deviation(arr, size);
  printf("The standard deviation of the array is %f\n", std_dev);

  // Calculate the median of an array of numbers
  float median_val = median(arr, size);
  printf("The median of the array is %f\n", median_val);

  // Calculate the covariance of two arrays of numbers
  float arr2[] = {11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
  float covariance_val = covariance(arr, arr2, size);
  printf("The covariance of the two arrays is %f\n", covariance_val);

  // Calculate the correlation coefficient of two arrays of numbers
  float correlation_coeff = correlation_coefficient(arr, arr2, size);
  printf("The correlation coefficient of the two arrays is %f\n", correlation_coeff);

  return 0;
}