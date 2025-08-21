//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Initialize variables
  int a = 5;
  int b = 10;
  double c = 1.5;
  double d = 2.5;

  // Perform basic arithmetic operations
  printf("a + b = %d\n", a + b);
  printf("a - b = %d\n", a - b);
  printf("a * b = %d\n", a * b);
  printf("a / b = %d\n", a / b);
  printf("a %% b = %d\n", a % b);

  // Perform floating-point arithmetic operations
  printf("c + d = %f\n", c + d);
  printf("c - d = %f\n", c - d);
  printf("c * d = %f\n", c * d);
  printf("c / d = %f\n", c / d);

  // Perform modulus operation on floating-point numbers
  printf("fmod(c, d) = %f\n", fmod(c, d));

  // Perform power operation
  printf("pow(c, d) = %f\n", pow(c, d));

  // Perform logarithm operations
  printf("log(c) = %f\n", log(c));
  printf("log10(c) = %f\n", log10(c));

  // Perform trigonometric operations
  printf("sin(c) = %f\n", sin(c));
  printf("cos(c) = %f\n", cos(c));
  printf("tan(c) = %f\n", tan(c));

  // Perform hyperbolic trigonometric operations
  printf("sinh(c) = %f\n", sinh(c));
  printf("cosh(c) = %f\n", cosh(c));
  printf("tanh(c) = %f\n", tanh(c));

  // Perform inverse trigonometric operations
  printf("asin(c) = %f\n", asin(c));
  printf("acos(c) = %f\n", acos(c));
  printf("atan(c) = %f\n", atan(c));

  // Perform inverse hyperbolic trigonometric operations
  printf("asinh(c) = %f\n", asinh(c));
  printf("acosh(c) = %f\n", acosh(c));
  printf("atanh(c) = %f\n", atanh(c));

  // Perform other mathematical operations
  printf("ceil(c) = %f\n", ceil(c));
  printf("floor(c) = %f\n", floor(c));
  printf("round(c) = %f\n", round(c));
  printf("fabs(c) = %f\n", fabs(c));

  return 0;
}