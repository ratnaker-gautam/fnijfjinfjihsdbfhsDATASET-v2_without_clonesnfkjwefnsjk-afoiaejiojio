//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to get the user's input
int getInput(char *prompt, double *value) {
  printf("%s", prompt);
  return scanf("%lf", value);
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
      return num1 / num2;
    case '^':
      return pow(num1, num2);
    default:
      return NAN;
  }
}

// Function to print the result
void printResult(double result) {
  if (isnan(result)) {
    printf("Invalid input\n");
  } else {
    printf("Result: %lf\n", result);
  }
}

int main() {
  // Declare variables
  double num1, num2;
  char operator;

  // Get the user's input
  if (getInput("Enter the first number: ", &num1) != 1) {
    printf("Invalid input\n");
    return EXIT_FAILURE;
  }
  if (getInput("Enter the operator: ", &operator) != 1) {
    printf("Invalid input\n");
    return EXIT_FAILURE;
  }
  if (getInput("Enter the second number: ", &num2) != 1) {
    printf("Invalid input\n");
    return EXIT_FAILURE;
  }

  // Perform the calculation
  double result = calculate(num1, num2, operator);

  // Print the result
  printResult(result);

  return EXIT_SUCCESS;
}