//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ada Lovelace
// Ada Lovelace style Scientific Calculator Implementation

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Declare variables
  double num1, num2, result;
  char operator;

  // Get user input
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the operator: ");
  scanf(" %c", &operator);
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Perform the calculation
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
        printf("Division by zero is undefined.\n");
        return 1;
      } else {
        result = num1 / num2;
      }
      break;
    case '^':
      result = pow(num1, num2);
      break;
    case '%':
      if ((int) num2 == 0) {
        printf("Modulo by zero is undefined.\n");
        return 1;
      } else {
        result = (int) num1 % (int) num2;
      }
      break;
    default:
      printf("Invalid operator.\n");
      return 1;
  }

  // Print the result
  printf("The result is: %lf\n", result);

  return 0;
}