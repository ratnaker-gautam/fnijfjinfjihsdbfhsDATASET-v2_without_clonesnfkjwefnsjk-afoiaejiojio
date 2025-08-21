//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations
#define MAX_ITERATIONS 100

// Define the tolerance for the convergence test
#define TOLERANCE 1e-6

// Define the initial guess for the root
#define INITIAL_GUESS 1.0

// Define the function to be solved
double f(double x) {
  return x * x - 2.0;
}

// Define the derivative of the function to be solved
double fprime(double x) {
  return 2.0 * x;
}

// Implement the Newton-Raphson method
double newton_raphson(double initial_guess) {
  // Initialize the current guess to the initial guess
  double current_guess = initial_guess;

  // Iterate until the convergence criterion is met
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    // Calculate the next guess using the Newton-Raphson formula
    double next_guess = current_guess - f(current_guess) / fprime(current_guess);

    // Check if the convergence criterion is met
    if (fabs(next_guess - current_guess) < TOLERANCE) {
      return next_guess;
    }

    // Update the current guess
    current_guess = next_guess;
  }

  // Return the final guess
  return current_guess;
}

int main() {
  // Solve the equation f(x) = 0 using the Newton-Raphson method
  double root = newton_raphson(INITIAL_GUESS);

  // Print the result
  printf("The root of the equation is: %f\n", root);

  return 0;
}