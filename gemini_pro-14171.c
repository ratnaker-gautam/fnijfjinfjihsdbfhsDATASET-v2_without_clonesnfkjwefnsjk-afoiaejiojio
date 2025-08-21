//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to get the operator from the user
char getOperator() {
  char operator;
  printf("Enter an operator (+, -, *, /, ^): ");
  scanf(" %c", &operator);
  return operator;
}

// Function to get the operands from the user
void getOperands(double *num1, double *num2) {
  printf("Enter two operands: ");
  scanf("%lf %lf", num1, num2);
}

// Function to perform the calculation
double calculate(double num1, double num2, char operator) {
  switch (operator) {
    case '+':
      return num1 + num2;
    case '-':
      return num1 - num2;
    case '*':
      return num1 * num2;
    case '/':
      if (num2 == 0) {
        printf("Division by zero is undefined.\n");
        return NAN;
      }
      return num1 / num2;
    case '^':
      return pow(num1, num2);
    default:
      printf("Invalid operator.\n");
      return NAN;
  }
}

// Function to print the result
void printResult(double result) {
  if (isnan(result)) {
    printf("Invalid input.\n");
  } else {
    printf("Result: %lf\n", result);
  }
}

int main() {
  // Introspection
  printf("This program is a simple scientific calculator.\n");
  printf("It can perform the following operations: +, -, *, /, ^\n");
  printf("-----------------------------------------\n");

  // Get the operator from the user
  char operator = getOperator();

  // Get the operands from the user
  double num1, num2;
  getOperands(&num1, &num2);

  // Perform the calculation
  double result = calculate(num1, num2, operator);

  // Print the result
  printResult(result);

  return 0;
}