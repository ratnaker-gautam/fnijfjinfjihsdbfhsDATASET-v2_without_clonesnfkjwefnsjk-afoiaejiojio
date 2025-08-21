//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main() {
  char operator;
  float num1, num2;

  // Display calculator menu
  printf("Welcome to the Scientific Calculator!\n");
  printf("Please select an operator:\n");
  printf("1. Addition (+) \n");
  printf("2. Subtraction (-) \n");
  printf("3. Multiplication (*) \n");
  printf("4. Division (/)\n");
  printf("5. Square Root (√)\n");
  printf("6. Exponential (x^y)\n");
  printf("Enter your choice: ");

  // Get the user's choice
  scanf("%c", &operator);

  // Get the first number
  printf("Enter the first number: ");
  scanf("%f", &num1);

  // Get the second number
  printf("Enter the second number: ");
  scanf("%f", &num2);

  // Perform the operation
  switch (operator) {
    case '+':
      printf("The result is: %.2f\n", num1 + num2);
      break;
    case '-':
      printf("The result is: %.2f\n", num1 - num2);
      break;
    case '*':
      printf("The result is: %.2f\n", num1 * num2);
      break;
    case '/':
      if (num2 == 0) {
        printf("Cannot divide by 0\n");
      } else {
        printf("The result is: %.2f\n", num1 / num2);
      }
      break;
    case '√':
      if (num1 < 0) {
        printf("Cannot take the square root of a negative number\n");
      } else {
        printf("The result is: %.2f\n", sqrt(num1));
      }
      break;
    case 'x^y':
      printf("The result is: %.2f\n", pow(num1, num2));
      break;
    default:
      printf("Invalid operator\n");
  }

  return 0;
}