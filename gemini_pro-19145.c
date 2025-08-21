//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
double logarithm(double a);
double square_root(double a);
double absolute_value(double a);
double factorial(double a);
double trigonometric_functions(double a, char op);

// Main function
int main() {
  // Declare variables
  double a, b;
  char op;

  // Get user input
  printf("Enter two numbers: ");
  scanf("%lf %lf", &a, &b);

  // Get the operator
  printf("Enter the operator (+, -, *, /, ^, ln, sqrt, abs, !, sin, cos, tan): ");
  scanf(" %c", &op);

  // Perform the operation
  double result;
  switch (op) {
    case '+':
      result = add(a, b);
      break;
    case '-':
      result = subtract(a, b);
      break;
    case '*':
      result = multiply(a, b);
      break;
    case '/':
      result = divide(a, b);
      break;
    case '^':
      result = power(a, b);
      break;
    case 'l':
    case 'L':
      result = logarithm(a);
      break;
    case 's':
    case 'S':
      result = square_root(a);
      break;
    case 'a':
    case 'A':
      result = absolute_value(a);
      break;
    case '!':
      result = factorial(a);
      break;
    case 'i':
    case 'I':
      result = trigonometric_functions(a, op);
      break;
    case 'c':
    case 'C':
      result = trigonometric_functions(a, op);
      break;
    case 't':
    case 'T':
      result = trigonometric_functions(a, op);
      break;
    default:
      printf("Invalid operator\n");
      return 1;
  }

  // Print the result
  printf("The result is: %lf\n", result);

  return 0;
}

// Function definitions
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
  if (b == 0) {
    printf("Error: Division by zero\n");
    return NAN;
  }
  return a / b;
}

double power(double a, double b) {
  return pow(a, b);
}

double logarithm(double a) {
  if (a <= 0) {
    printf("Error: Logarithm of a non-positive number\n");
    return NAN;
  }
  return log(a);
}

double square_root(double a) {
  if (a < 0) {
    printf("Error: Square root of a negative number\n");
    return NAN;
  }
  return sqrt(a);
}

double absolute_value(double a) {
  return fabs(a);
}

double factorial(double a) {
  if (a < 0) {
    printf("Error: Factorial of a negative number\n");
    return NAN;
  }
  double result = 1;
  for (int i = 1; i <= a; i++) {
    result *= i;
  }
  return result;
}

double trigonometric_functions(double a, char op) {
  switch (op) {
    case 'i':
    case 'I':
      return sin(a);
    case 'c':
    case 'C':
      return cos(a);
    case 't':
    case 'T':
      return tan(a);
    default:
      printf("Invalid operator\n");
      return NAN;
  }
}