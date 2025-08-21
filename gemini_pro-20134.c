//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define some constants
#define PI 3.14159265358979323846
#define E 2.71828182845904523536

// Define some functions
double add(double a, double b) {
  return a + b;
}

double subtract(double a, double b) {
  return a - b;
}

double multiply(double a, double b) {
  return a * b;
}

double divide(double a, double b) {
  return a / b;
}

double power(double a, double b) {
  return pow(a, b);
}

double square_root(double a) {
  return sqrt(a);
}

double absolute_value(double a) {
  return fabs(a);
}

double sine(double a) {
  return sin(a);
}

double cosine(double a) {
  return cos(a);
}

double tangent(double a) {
  return tan(a);
}

double arcsine(double a) {
  return asin(a);
}

double arccosine(double a) {
  return acos(a);
}

double arctangent(double a) {
  return atan(a);
}

double hyperbolic_sine(double a) {
  return sinh(a);
}

double hyperbolic_cosine(double a) {
  return cosh(a);
}

double hyperbolic_tangent(double a) {
  return tanh(a);
}

double inverse_hyperbolic_sine(double a) {
  return asinh(a);
}

double inverse_hyperbolic_cosine(double a) {
  return acosh(a);
}

double inverse_hyperbolic_tangent(double a) {
  return atanh(a);
}

// Define the main function
int main() {
  // Declare some variables
  double a, b, c;

  // Get input from the user
  printf("Enter a number: ");
  scanf("%lf", &a);

  printf("Enter another number: ");
  scanf("%lf", &b);

  // Perform some calculations
  c = add(a, b);
  printf("a + b = %lf\n", c);

  c = subtract(a, b);
  printf("a - b = %lf\n", c);

  c = multiply(a, b);
  printf("a * b = %lf\n", c);

  c = divide(a, b);
  printf("a / b = %lf\n", c);

  c = power(a, b);
  printf("a ^ b = %lf\n", c);

  c = square_root(a);
  printf("sqrt(a) = %lf\n", c);

  c = absolute_value(a);
  printf("abs(a) = %lf\n", c);

  c = sine(a);
  printf("sin(a) = %lf\n", c);

  c = cosine(a);
  printf("cos(a) = %lf\n", c);

  c = tangent(a);
  printf("tan(a) = %lf\n", c);

  c = arcsine(a);
  printf("arcsin(a) = %lf\n", c);

  c = arccosine(a);
  printf("arccos(a) = %lf\n", c);

  c = arctangent(a);
  printf("arctan(a) = %lf\n", c);

  c = hyperbolic_sine(a);
  printf("sinh(a) = %lf\n", c);

  c = hyperbolic_cosine(a);
  printf("cosh(a) = %lf\n", c);

  c = hyperbolic_tangent(a);
  printf("tanh(a) = %lf\n", c);

  c = inverse_hyperbolic_sine(a);
  printf("asinh(a) = %lf\n", c);

  c = inverse_hyperbolic_cosine(a);
  printf("acosh(a) = %lf\n", c);

  c = inverse_hyperbolic_tangent(a);
  printf("atanh(a) = %lf\n", c);

  // Return 0 to indicate that the program ran successfully
  return 0;
}