//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
/*
 * Scientific Calculator Implementation Example
 *
 * A program that takes input from the user and performs various mathematical operations.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  char operation;
  double num1, num2;

  printf("Welcome to the scientific calculator!\n");
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the second number: ");
  scanf("%lf", &num2);
  printf("Enter the operation (+, -, *, /, ^, sqrt, log, sin, cos, tan): ");
  scanf(" %c", &operation);

  switch (operation) {
    case '+':
      printf("Result: %.2lf\n", num1 + num2);
      break;
    case '-':
      printf("Result: %.2lf\n", num1 - num2);
      break;
    case '*':
      printf("Result: %.2lf\n", num1 * num2);
      break;
    case '/':
      printf("Result: %.2lf\n", num1 / num2);
      break;
    case '^':
      printf("Result: %.2lf\n", pow(num1, num2));
      break;
    case 'sqrt':
      printf("Result: %.2lf\n", sqrt(num1));
      break;
    case 'log':
      printf("Result: %.2lf\n", log10(num1));
      break;
    case 'sin':
      printf("Result: %.2lf\n", sin(num1));
      break;
    case 'cos':
      printf("Result: %.2lf\n", cos(num1));
      break;
    case 'tan':
      printf("Result: %.2lf\n", tan(num1));
      break;
    default:
      printf("Invalid operation.\n");
      break;
  }

  return 0;
}