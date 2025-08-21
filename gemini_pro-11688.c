//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: genius
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
double add(double num1, double num2);
double subtract(double num1, double num2);
double multiply(double num1, double num2);
double divide(double num1, double num2);
double power(double base, double exponent);
double squareRoot(double num);

int main() {
  // Declare variables
  double num1, num2;
  char operator;

  // Get input from the user
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the operator: ");
  scanf(" %c", &operator);
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Perform the calculation based on the operator
  double result;
  switch (operator) {
  case '+':
    result = add(num1, num2);
    break;
  case '-':
    result = subtract(num1, num2);
    break;
  case '*':
    result = multiply(num1, num2);
    break;
  case '/':
    result = divide(num1, num2);
    break;
  case '^':
    result = power(num1, num2);
    break;
  case 's':
    result = squareRoot(num1);
    break;
  default:
    printf("Invalid operator");
    return 1;
  }

  // Print the result
  printf("The result is: %lf\n", result);

  return 0;
}

// Function definitions
double add(double num1, double num2) {
  return num1 + num2;
}

double subtract(double num1, double num2) {
  return num1 - num2;
}

double multiply(double num1, double num2) {
  return num1 * num2;
}

double divide(double num1, double num2) {
  if (num2 == 0) {
    printf("Cannot divide by zero");
    return NAN;
  }
  return num1 / num2;
}

double power(double base, double exponent) {
  return pow(base, exponent);
}

double squareRoot(double num) {
  if (num < 0) {
    printf("Cannot take the square root of a negative number");
    return NAN;
  }
  return sqrt(num);
}