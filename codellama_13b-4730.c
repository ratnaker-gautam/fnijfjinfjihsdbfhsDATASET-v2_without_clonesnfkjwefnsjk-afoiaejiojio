//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  char option;
  double num1, num2;
  printf("Scientific Calculator\n");
  printf("1. Add\n");
  printf("2. Subtract\n");
  printf("3. Multiply\n");
  printf("4. Divide\n");
  printf("5. Power\n");
  printf("6. Square Root\n");
  printf("7. Exit\n");
  printf("Enter your choice: ");
  scanf("%c", &option);
  switch (option) {
    case '1':
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      printf("Addition of %lf and %lf is: %lf\n", num1, num2, num1 + num2);
      break;
    case '2':
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      printf("Subtraction of %lf and %lf is: %lf\n", num1, num2, num1 - num2);
      break;
    case '3':
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      printf("Multiplication of %lf and %lf is: %lf\n", num1, num2, num1 * num2);
      break;
    case '4':
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      printf("Division of %lf and %lf is: %lf\n", num1, num2, num1 / num2);
      break;
    case '5':
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      printf("Power of %lf to the power of %lf is: %lf\n", num1, num2, pow(num1, num2));
      break;
    case '6':
      printf("Enter a number: ");
      scanf("%lf", &num1);
      printf("Square root of %lf is: %lf\n", num1, sqrt(num1));
      break;
    case '7':
      printf("Exiting...\n");
      break;
    default:
      printf("Invalid input\n");
      break;
  }
  return 0;
}