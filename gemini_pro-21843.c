//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mind-bending
#include <stdio.h>
#include <math.h>

// Constants
#define PI 3.14159265358979323846

// Mathematical operations
#define ADD(x, y) ((x) + (y))
#define SUB(x, y) ((x) - (y))
#define MUL(x, y) ((x) * (y))
#define DIV(x, y) ((x) / (y))
#define POW(x, y) pow((x), (y))
#define SQRT(x) sqrt(x)
#define ABS(x) fabs(x)

// Trigonometric functions
#define SIN(x) sin(x)
#define COS(x) cos(x)
#define TAN(x) tan(x)
#define ASIN(x) asin(x)
#define ACOS(x) acos(x)
#define ATAN(x) atan(x)

// Hyperbolic functions
#define SINH(x) sinh(x)
#define COSH(x) cosh(x)
#define TANH(x) tanh(x)
#define ASINH(x) asinh(x)
#define ACOSH(x) acosh(x)
#define ATANH(x) atanh(x)

int main() {
  // Variables
  double num1, num2, result;

  // Input
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Operations
  result = ADD(num1, num2);
  printf("Addition: %.2lf\n", result);
  result = SUB(num1, num2);
  printf("Subtraction: %.2lf\n", result);
  result = MUL(num1, num2);
  printf("Multiplication: %.2lf\n", result);
  result = DIV(num1, num2);
  printf("Division: %.2lf\n", result);
  result = POW(num1, num2);
  printf("Power: %.2lf\n", result);
  result = SQRT(num1);
  printf("Square root: %.2lf\n", result);
  result = ABS(num1);
  printf("Absolute value: %.2lf\n", result);
  result = SIN(num1);
  printf("Sine: %.2lf\n", result);
  result = COS(num1);
  printf("Cosine: %.2lf\n", result);
  result = TAN(num1);
  printf("Tangent: %.2lf\n", result);
  result = ASIN(num1);
  printf("Arcsine: %.2lf\n", result);
  result = ACOS(num1);
  printf("Arccosine: %.2lf\n", result);
  result = ATAN(num1);
  printf("Arctangent: %.2lf\n", result);
  result = SINH(num1);
  printf("Hyperbolic sine: %.2lf\n", result);
  result = COSH(num1);
  printf("Hyperbolic cosine: %.2lf\n", result);
  result = TANH(num1);
  printf("Hyperbolic tangent: %.2lf\n", result);
  result = ASINH(num1);
  printf("Hyperbolic arcsine: %.2lf\n", result);
  result = ACOSH(num1);
  printf("Hyperbolic arccosine: %.2lf\n", result);
  result = ATANH(num1);
  printf("Hyperbolic arctangent: %.2lf\n", result);

  return 0;
}