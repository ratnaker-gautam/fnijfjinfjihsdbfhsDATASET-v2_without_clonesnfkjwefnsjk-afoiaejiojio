//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: cheerful
// Cheerful Scientific Calculator Implementation
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the possible operations
#define OPERATIONS 7

// Define the functions
void getInput(char*, double*, double*);
void performOperation(double, double, char, double*);
void displayResult(double);

int main() {
  // Initialize variables
  char operation;
  double num1, num2, result;

  // Get the input
  getInput(&operation, &num1, &num2);

  // Perform the operation
  performOperation(num1, num2, operation, &result);

  // Display the result
  displayResult(result);

  return 0;
}

// Get the input from the user
void getInput(char* operation, double* num1, double* num2) {
  printf("Enter the operation (+, -, *, /, ^): ");
  scanf("%c", operation);
  printf("Enter the first number: ");
  scanf("%lf", num1);
  printf("Enter the second number: ");
  scanf("%lf", num2);
}

// Perform the operation
void performOperation(double num1, double num2, char operation, double* result) {
  switch (operation) {
    case '+':
      *result = num1 + num2;
      break;
    case '-':
      *result = num1 - num2;
      break;
    case '*':
      *result = num1 * num2;
      break;
    case '/':
      *result = num1 / num2;
      break;
    case '^':
      *result = pow(num1, num2);
      break;
    default:
      printf("Invalid operation. Try again.");
      exit(1);
  }
}

// Display the result
void displayResult(double result) {
  printf("The result is: %lf\n", result);
}