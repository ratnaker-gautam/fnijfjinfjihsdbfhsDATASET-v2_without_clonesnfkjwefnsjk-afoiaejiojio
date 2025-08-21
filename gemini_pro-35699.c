//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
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

// Function to calculate the power of a number
double power(double x, int y) {
  if (y == 0) {
    return 1;
  } else if (y > 0) {
    return x * power(x, y - 1);
  } else {
    return 1 / power(x, -y);
  }
}

// Function to calculate the logarithm of a number
double logarithm(double x, double y) {
  if (x <= 0) {
    printf("Error: The logarithm of a non-positive number is undefined.\n");
    return NAN;
  } else if (y <= 0) {
    printf("Error: The logarithm of a non-positive base is undefined.\n");
    return NAN;
  } else {
    return log(x) / log(y);
  }
}

// Function to calculate the trigonometric sine of a number
double sine(double x) {
  return sin(x);
}

// Function to calculate the trigonometric cosine of a number
double cosine(double x) {
  return cos(x);
}

// Function to calculate the trigonometric tangent of a number
double tangent(double x) {
  return tan(x);
}

// Function to calculate the inverse trigonometric sine of a number
double arcsine(double x) {
  return asin(x);
}

// Function to calculate the inverse trigonometric cosine of a number
double arccosine(double x) {
  return acos(x);
}

// Function to calculate the inverse trigonometric tangent of a number
double arctangent(double x) {
  return atan(x);
}

int main() {
  // Define the variables
  char operation;
  double operand1, operand2, result;

  // Get the input
  printf("Enter the operator (+, -, *, /, ^, %, !, log, sin, cos, tan, asin, acos, atan): ");
  scanf(" %c", &operation);
  printf("Enter the first operand: ");
  scanf(" %lf", &operand1);
  if (operation != '!') {
    printf("Enter the second operand: ");
    scanf(" %lf", &operand2);
  }

  // Perform the calculation
  switch (operation) {
    case '+':
      result = operand1 + operand2;
      break;
    case '-':
      result = operand1 - operand2;
      break;
    case '*':
      result = operand1 * operand2;
      break;
    case '/':
      if (operand2 == 0) {
        printf("Error: Division by zero is undefined.\n");
        result = NAN;
      } else {
        result = operand1 / operand2;
      }
      break;
    case '^':
      result = power(operand1, operand2);
      break;
    case '%':
      result = fmod(operand1, operand2);
      break;
    case '!':
      result = factorial(operand1);
      break;
    case 'l':
      result = logarithm(operand1, operand2);
      break;
    case 's':
      result = sine(operand1);
      break;
    case 'c':
      result = cosine(operand1);
      break;
    case 't':
      result = tangent(operand1);
      break;
    case 'a':
      result = arcsine(operand1);
      break;
    case 'o':
      result = arccosine(operand1);
      break;
    case 'n':
      result = arctangent(operand1);
      break;
    default:
      printf("Error: Invalid operator.\n");
      result = NAN;
  }

  // Print the result
  if (!isnan(result)) {
    printf("Result: %lf\n", result);
  }

  return 0;
}