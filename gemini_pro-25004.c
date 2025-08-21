//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
        printf("Error: Division by zero is undefined.\n");
        return NAN;
      } else {
        return num1 / num2;
      }
    case '^':
      return pow(num1, num2);
    default:
      printf("Error: Invalid operator.\n");
      return NAN;
  }
}

// Function to get the input from the user
void getInput(double *num1, double *num2, char *operator) {
  printf("Enter the first number: ");
  scanf("%lf", num1);

  printf("Enter the second number: ");
  scanf("%lf", num2);

  printf("Enter the operator (+, -, *, /, ^): ");
  scanf(" %c", operator);
}

// Function to print the result
void printResult(double result) {
  if (isnan(result)) {
    printf("Invalid input or operation. Please try again.\n");
  } else {
    printf("The result is: %lf\n", result);
  }
}

int main() {
  double num1, num2;
  char operator;

  // Get the input from the user
  getInput(&num1, &num2, &operator);

  // Perform the calculation
  double result = calculate(num1, num2, operator);

  // Print the result
  printResult(result);

  return 0;
}