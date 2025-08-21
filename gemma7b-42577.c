//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Define the scientific calculator function
void scientific_calculator() {
  // Declare variables
  double num1, num2, result, exponent;
  char operator;

  // Get the first number from the user
  printf("Enter the first number: ");
  scanf("%lf", &num1);

  // Get the operator
  printf("Enter the operator (+, -, *, /, %): ");
  scanf(" %c", &operator);

  // Get the second number from the user
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Calculate the result
  switch (operator) {
    case '+':
      result = num1 + num2;
      break;
    case '-':
      result = num1 - num2;
      break;
    case '*':
      result = num1 * num2;
      break;
    case '/':
      if (num2 == 0) {
        printf("Cannot divide by zero\n");
      } else {
        result = num1 / num2;
      }
      break;
    case '%':
      exponent = num2;
      result = num1 * pow(num2, exponent);
      break;
    default:
      printf("Invalid operator\n");
  }

  // Display the result
  printf("The result is: %.2lf\n", result);
}

int main() {
  scientific_calculator();

  return 0;
}