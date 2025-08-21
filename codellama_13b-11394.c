//Code Llama-13B DATASET v1.0 Category: Error handling ; Style: scientific
// C Program to demonstrate Unique Error Handling in Scientific Style
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <errno.h>
#include <string.h>

// Function to calculate square root of a number
double sqrt_num(double num) {
  if (num < 0) {
    fprintf(stderr, "Error: Cannot calculate square root of negative number\n");
    exit(EXIT_FAILURE);
  }
  double result = sqrt(num);
  return result;
}

// Function to calculate factorial of a number
int factorial(int num) {
  if (num < 0) {
    fprintf(stderr, "Error: Factorial of negative number is not defined\n");
    exit(EXIT_FAILURE);
  }
  int result = 1;
  for (int i = 1; i <= num; i++) {
    result *= i;
  }
  return result;
}

// Function to calculate inverse of a number
double inverse(double num) {
  if (num == 0) {
    fprintf(stderr, "Error: Cannot calculate inverse of zero\n");
    exit(EXIT_FAILURE);
  }
  double result = 1 / num;
  return result;
}

int main() {
  double num = 100;
  double result;

  // Calculate square root of a number
  result = sqrt_num(num);
  printf("Square root of %lf is %lf\n", num, result);

  // Calculate factorial of a number
  int factorial_num = 5;
  result = factorial(factorial_num);
  printf("Factorial of %d is %d\n", factorial_num, result);

  // Calculate inverse of a number
  double inverse_num = 2;
  result = inverse(inverse_num);
  printf("Inverse of %lf is %lf\n", inverse_num, result);

  return 0;
}