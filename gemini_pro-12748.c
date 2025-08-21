//GEMINI-pro DATASET v1.0 Category: File handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A function to compute the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// A function to compute the binomial coefficient
int binomial(int n, int k) {
  return factorial(n) / (factorial(k) * factorial(n - k));
}

// A function to compute the sum of the first n terms of a geometric series
double geometric_sum(int n, double r) {
  return pow(r, n) / (1 - r);
}

// A function to compute the sum of the first n terms of an arithmetic series
double arithmetic_sum(int n, double a, double d) {
  return n * (a + (n - 1) * d) / 2;
}

// A function to compute the area of a triangle
double triangle_area(double a, double b, double c) {
  double s = (a + b + c) / 2;
  return sqrt(s * (s - a) * (s - b) * (s - c));
}

// A function to compute the volume of a sphere
double sphere_volume(double r) {
  return 4 / 3 * M_PI * pow(r, 3);
}

// A function to compute the surface area of a sphere
double sphere_surface_area(double r) {
  return 4 * M_PI * pow(r, 2);
}

// A function to compute the derivative of a function
double derivative(double (*f)(double), double x, double h) {
  return (f(x + h) - f(x)) / h;
}

// A function to compute the integral of a function
double integral(double (*f)(double), double a, double b, double n) {
  double h = (b - a) / n;
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += f(a + i * h) * h;
  }
  return sum;
}

int main() {
  // Compute the factorial of 5
  int result = factorial(5);
  printf("The factorial of 5 is: %d\n", result);

  // Compute the binomial coefficient of 10 choose 5
  result = binomial(10, 5);
  printf("The binomial coefficient of 10 choose 5 is: %d\n", result);

  // Compute the sum of the first 10 terms of a geometric series with r = 2
  double sum = geometric_sum(10, 2);
  printf("The sum of the first 10 terms of a geometric series with r = 2 is: %f\n", sum);

  // Compute the sum of the first 10 terms of an arithmetic series with a = 1 and d = 2
  sum = arithmetic_sum(10, 1, 2);
  printf("The sum of the first 10 terms of an arithmetic series with a = 1 and d = 2 is: %f\n", sum);

  // Compute the area of a triangle with sides of length 3, 4, and 5
  double area = triangle_area(3, 4, 5);
  printf("The area of a triangle with sides of length 3, 4, and 5 is: %f\n", area);

  // Compute the volume of a sphere with radius 5
  double volume = sphere_volume(5);
  printf("The volume of a sphere with radius 5 is: %f\n", volume);

  // Compute the surface area of a sphere with radius 5
  double surface_area = sphere_surface_area(5);
  printf("The surface area of a sphere with radius 5 is: %f\n", surface_area);

  // Compute the derivative of the function f(x) = x^2 at x = 2
  double f(double x) { return x * x; }
  double derivative_result = derivative(f, 2, 0.001);
  printf("The derivative of the function f(x) = x^2 at x = 2 is: %f\n", derivative_result);

  // Compute the integral of the function f(x) = x from 0 to 1
  double integral_result = integral(f, 0, 1, 1000);
  printf("The integral of the function f(x) = x from 0 to 1 is: %f\n", integral_result);

  return 0;
}