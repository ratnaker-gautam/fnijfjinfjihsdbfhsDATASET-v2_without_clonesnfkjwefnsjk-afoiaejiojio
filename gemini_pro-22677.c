//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations.
#define MAX_ITERATIONS 100

// Define the tolerance for the error.
#define TOLERANCE 1e-6

// Function to calculate the square root of a number using the Newton-Raphson method.
double square_root(double number) {
  // Check if the number is negative.
  if (number < 0) {
    fprintf(stderr, "Error: The number must be non-negative.\n");
    exit(EXIT_FAILURE);
  }

  // Initialize the guess.
  double guess = number / 2;

  // Iterate until the guess is within the tolerance.
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    double new_guess = 0.5 * (guess + number / guess);
    if (fabs(new_guess - guess) < TOLERANCE) {
      return new_guess;
    }
    guess = new_guess;
  }

  // The guess did not converge within the maximum number of iterations.
  fprintf(stderr, "Error: The guess did not converge within the maximum number of iterations.\n");
  exit(EXIT_FAILURE);
}

// Function to calculate the sine of a number using the Taylor series.
double sine(double number) {
  // Initialize the sum.
  double sum = 0;

  // Iterate over the terms of the Taylor series.
  for (int i = 1; i <= MAX_ITERATIONS; i++) {
    double term = pow(-1, i + 1) * pow(number, 2 * i - 1) / factorial(2 * i - 1);
    sum += term;
  }

  // Return the sum.
  return sum;
}

// Function to calculate the factorial of a number.
int factorial(int number) {
  // Check if the number is negative.
  if (number < 0) {
    fprintf(stderr, "Error: The number must be non-negative.\n");
    exit(EXIT_FAILURE);
  }

  // Initialize the factorial.
  int factorial = 1;

  // Iterate over the numbers from 1 to the number.
  for (int i = 1; i <= number; i++) {
    factorial *= i;
  }

  // Return the factorial.
  return factorial;
}

// Main function.
int main() {
  // Declare the variables.
  double number;
  double square_root_result;
  double sine_result;

  // Get the number from the user.
  printf("Enter a number: ");
  scanf("%lf", &number);

  // Calculate the square root of the number.
  square_root_result = square_root(number);

  // Calculate the sine of the number.
  sine_result = sine(number);

  // Print the results.
  printf("The square root of %lf is %lf.\n", number, square_root_result);
  printf("The sine of %lf is %lf.\n", number, sine_result);

  // Return 0 to indicate success.
  return 0;
}