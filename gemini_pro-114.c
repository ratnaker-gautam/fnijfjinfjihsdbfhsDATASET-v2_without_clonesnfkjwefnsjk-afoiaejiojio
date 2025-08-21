//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations
#define MAX_ITERATIONS 1000000

// Define the tolerance for the error
#define TOLERANCE 0.000001

// Define the function to be integrated
double f(double x) {
  return sin(x);
}

// Define the trapezoidal rule for numerical integration
double trapezoidal_rule(double a, double b, int n) {
  double h = (b - a) / n;
  double sum = 0;
  for (int i = 1; i < n; i++) {
    sum += f(a + i * h);
  }
  return h * (0.5 * f(a) + sum + 0.5 * f(b));
}

// Define the midpoint rule for numerical integration
double midpoint_rule(double a, double b, int n) {
  double h = (b - a) / n;
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += f(a + (i + 0.5) * h);
  }
  return h * sum;
}

// Define the Simpson's rule for numerical integration
double simpsons_rule(double a, double b, int n) {
  double h = (b - a) / n;
  double sum1 = 0;
  double sum2 = 0;
  for (int i = 1; i < n; i += 2) {
    sum1 += f(a + i * h);
  }
  for (int i = 2; i < n; i += 2) {
    sum2 += f(a + i * h);
  }
  return h * (f(a) + 4 * sum1 + 2 * sum2 + f(b)) / 3;
}

// Define the main function
int main() {
  // Define the lower and upper bounds of the integral
  double a = 0;
  double b = M_PI;

  // Define the number of subintervals
  int n = 1000;

  // Calculate the integral using the trapezoidal rule
  double trapezoidal_integral = trapezoidal_rule(a, b, n);

  // Calculate the integral using the midpoint rule
  double midpoint_integral = midpoint_rule(a, b, n);

  // Calculate the integral using the Simpson's rule
  double simpsons_integral = simpsons_rule(a, b, n);

  // Print the results
  printf("Trapezoidal rule: %.15f\n", trapezoidal_integral);
  printf("Midpoint rule: %.15f\n", midpoint_integral);
  printf("Simpson's rule: %.15f\n", simpsons_integral);

  // Check if the error is within the tolerance
  double error = fabs( simpsons_integral - trapezoidal_integral );
  if (error < TOLERANCE) {
    printf("The error is within the tolerance.\n");
  } else {
    printf("The error is not within the tolerance.\n");
  }
  return 0;
}