//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations
#define MAX_ITERATIONS 100000

// Define the tolerance for convergence
#define TOLERANCE 0.000001

// Define the function to be solved
double f(double x) {
  return x * x * x - 1;
}

// Define the derivative of the function
double fprime(double x) {
  return 3 * x * x;
}

// Implement the Newton-Raphson method
double newton_raphson(double initial_guess) {
  double x = initial_guess;
  int iteration = 0;

  while (iteration < MAX_ITERATIONS) {
    double fx = f(x);
    double fprimex = fprime(x);

    if (fabs(fx) < TOLERANCE) {
      return x;
    }

    x = x - fx / fprimex;
    iteration++;
  }

  printf("Newton-Raphson method failed to converge.\n");
  return NAN;
}

// Implement the Secant method
double secant(double x0, double x1) {
  double x = x1 - f(x1) * (x1 - x0) / (f(x1) - f(x0));
  int iteration = 0;

  while (iteration < MAX_ITERATIONS) {
    double fx = f(x);

    if (fabs(fx) < TOLERANCE) {
      return x;
    }

    x0 = x1;
    x1 = x;
    x = x1 - fx * (x1 - x0) / (f(x1) - f(x0));
    iteration++;
  }

  printf("Secant method failed to converge.\n");
  return NAN;
}

// Implement the Bisection method
double bisection(double a, double b) {
  double x = (a + b) / 2;
  int iteration = 0;

  while (iteration < MAX_ITERATIONS) {
    double fx = f(x);

    if (fabs(fx) < TOLERANCE) {
      return x;
    }

    if (fx * f(a) < 0) {
      b = x;
    } else {
      a = x;
    }

    x = (a + b) / 2;
    iteration++;
  }

  printf("Bisection method failed to converge.\n");
  return NAN;
}

// Main function
int main() {
  double initial_guess = 1;
  double x0 = 0.5;
  double x1 = 1.0;
  double a = 0.0;
  double b = 2.0;

  printf("Newton-Raphson method: %.10f\n", newton_raphson(initial_guess));
  printf("Secant method: %.10f\n", secant(x0, x1));
  printf("Bisection method: %.10f\n", bisection(a, b));

  return 0;
}