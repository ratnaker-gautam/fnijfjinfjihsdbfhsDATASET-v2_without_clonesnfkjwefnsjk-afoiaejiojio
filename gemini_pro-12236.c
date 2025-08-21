//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main() {
  // Declare variables
  float num1, num2, result;
  char operator;

  // Display a welcome message
  printf("Welcome to the C Scientific Calculator!\n");

  // Get the first number from the user
  printf("Enter the first number: ");
  scanf("%f", &num1);

  // Get the operator from the user
  printf("Enter the operator (+, -, *, /, ^, %, sin, cos, tan, log): ");
  scanf(" %c", &operator);

  // Get the second number from the user
  if (operator != 's' && operator != 'c' && operator != 't' && operator != 'l') {
    printf("Enter the second number: ");
    scanf("%f", &num2);
  }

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
        printf("Error: Division by zero is undefined.\n");
        exit(1);
      }
      result = num1 / num2;
      break;
    case '^':
      result = pow(num1, num2);
      break;
    case '%':
      result = fmod(num1, num2);
      break;
    case 's':
      result = sin(num1);
      break;
    case 'c':
      result = cos(num1);
      break;
    case 't':
      result = tan(num1);
      break;
    case 'l':
      result = log(num1);
      break;
    default:
      printf("Error: Invalid operator.\n");
      exit(1);
  }

  // Display the result
  printf("Result: %f\n", result);
}