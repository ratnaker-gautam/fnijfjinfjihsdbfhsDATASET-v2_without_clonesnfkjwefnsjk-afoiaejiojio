//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159

void main() {
  int choice;
  float num1, num2, result;
  char operator;

  // Display calculator options
  printf("_____________________\n");
  printf("Welcome to the Calculator!\n");
  printf("_____________________\n");
  printf("1. Addition (+)   2. Subtraction (-)  \n");
  printf("3. Multiplication (*)   4. Division (/)\n");
  printf("5. Square Root (√)  6. Pi (π)\n");
  printf("Please select an option: ");

  // Get user input
  scanf("%d", &choice);

  // Operate based on user selection
  switch (choice) {
    case 1:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 + num2;
      printf("The result is: %.2f\n", result);
      break;
    case 2:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 - num2;
      printf("The result is: %.2f\n", result);
      break;
    case 3:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 * num2;
      printf("The result is: %.2f\n", result);
      break;
    case 4:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 / num2;
      printf("The result is: %.2f\n", result);
      break;
    case 5:
      printf("Enter a number: ");
      scanf("%f", &num1);
      result = sqrt(num1);
      printf("The square root is: %.2f\n", result);
      break;
    case 6:
      printf("The value of Pi (π) is: %.2f\n", PI);
      break;
    default:
      printf("Invalid input. Please try again.\n");
  }

  // Display goodbye message
  printf("Thank you for using the Calculator!\n");

  return 0;
}