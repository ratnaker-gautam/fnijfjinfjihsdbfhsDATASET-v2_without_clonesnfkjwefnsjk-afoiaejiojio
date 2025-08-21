//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Function to calculate the sum of the first n natural numbers
int sum_of_naturals(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n + sum_of_naturals(n - 1);
  }
}

// Function to calculate the product of the first n natural numbers
int product_of_naturals(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * product_of_naturals(n - 1);
  }
}

// Function to calculate the average of the first n natural numbers
double average_of_naturals(int n) {
  return (double)sum_of_naturals(n) / n;
}

// Function to calculate the square root of a number
double square_root(double n) {
  return sqrt(n);
}

// Function to calculate the sine of a number
double sine(double n) {
  return sin(n);
}

// Function to calculate the cosine of a number
double cosine(double n) {
  return cos(n);
}

// Function to calculate the tangent of a number
double tangent(double n) {
  return tan(n);
}

// Function to calculate the arc sine of a number
double arcsine(double n) {
  return asin(n);
}

// Function to calculate the arc cosine of a number
double arccosine(double n) {
  return acos(n);
}

// Function to calculate the arc tangent of a number
double arctangent(double n) {
  return atan(n);
}

// Function to calculate the hyperbolic sine of a number
double sinh(double n) {
  return sinh(n);
}

// Function to calculate the hyperbolic cosine of a number
double cosh(double n) {
  return cosh(n);
}

// Function to calculate the hyperbolic tangent of a number
double tanh(double n) {
  return tanh(n);
}

// Function to calculate the inverse hyperbolic sine of a number
double arcsinh(double n) {
  return asinh(n);
}

// Function to calculate the inverse hyperbolic cosine of a number
double arccosh(double n) {
  return acosh(n);
}

// Function to calculate the inverse hyperbolic tangent of a number
double arctanh(double n) {
  return atanh(n);
}

int main() {
  // Print the factorial of 5
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the sum of the first 10 natural numbers
  printf("Sum of the first 10 natural numbers: %d\n", sum_of_naturals(10));

  // Print the product of the first 5 natural numbers
  printf("Product of the first 5 natural numbers: %d\n", product_of_naturals(5));

  // Print the average of the first 10 natural numbers
  printf("Average of the first 10 natural numbers: %.2f\n", average_of_naturals(10));

  // Print the square root of 2
  printf("Square root of 2: %.2f\n", square_root(2));

  // Print the sine of pi/2
  printf("Sine of pi/2: %.2f\n", sine(M_PI / 2));

  // Print the cosine of pi
  printf("Cosine of pi: %.2f\n", cosine(M_PI));

  // Print the tangent of pi/4
  printf("Tangent of pi/4: %.2f\n", tangent(M_PI / 4));

  // Print the arc sine of 1/2
  printf("Arc sine of 1/2: %.2f\n", arcsine(0.5));

  // Print the arc cosine of 0
  printf("Arc cosine of 0: %.2f\n", arccosine(0));

  // Print the arc tangent of 1
  printf("Arc tangent of 1: %.2f\n", arctangent(1));

  // Print the hyperbolic sine of 1
  printf("Hyperbolic sine of 1: %.2f\n", sinh(1));

  // Print the hyperbolic cosine of 1
  printf("Hyperbolic cosine of 1: %.2f\n", cosh(1));

  // Print the hyperbolic tangent of 1
  printf("Hyperbolic tangent of 1: %.2f\n", tanh(1));

  // Print the inverse hyperbolic sine of 1
  printf("Inverse hyperbolic sine of 1: %.2f\n", arcsinh(1));

  // Print the inverse hyperbolic cosine of 1
  printf("Inverse hyperbolic cosine of 1: %.2f\n", arccosh(1));

  // Print the inverse hyperbolic tangent of 1
  printf("Inverse hyperbolic tangent of 1: %.2f\n", arctanh(1));

  return 0;
}