//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  int choice;
  float num1, num2, result;

  printf("Scientific Calculator\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Exponents\n");
  printf("6. Square Root\n");
  printf("7. Trigonometric Functions\n");
  printf("8. Logarithmic Functions\n");
  printf("9. Exit\n");

  printf("\nEnter your choice: ");
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 + num2;
      printf("The sum is: %f\n", result);
      break;
    case 2:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 - num2;
      printf("The difference is: %f\n", result);
      break;
    case 3:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 * num2;
      printf("The product is: %f\n", result);
      break;
    case 4:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      if (num2 == 0) {
        printf("Division by zero is undefined\n");
      } else {
        result = num1 / num2;
        printf("The quotient is: %f\n", result);
      }
      break;
    case 5:
      printf("Enter a number and an exponent: ");
      scanf("%f %f", &num1, &num2);
      result = pow(num1, num2);
      printf("The result is: %f\n", result);
      break;
    case 6:
      printf("Enter a number: ");
      scanf("%f", &num1);
      if (num1 < 0) {
        printf("Square root of a negative number is undefined\n");
      } else {
        result = sqrt(num1);
        printf("The square root is: %f\n", result);
      }
      break;
    case 7:
      printf("Enter an angle in degrees: ");
      scanf("%f", &num1);
      printf("1. Sine\n");
      printf("2. Cosine\n");
      printf("3. Tangent\n");
      printf("Enter your choice: ");
      scanf("%d", &choice);
      switch (choice) {
        case 1:
          result = sin(num1 * M_PI / 180);
          printf("The sine is: %f\n", result);
          break;
        case 2:
          result = cos(num1 * M_PI / 180);
          printf("The cosine is: %f\n", result);
          break;
        case 3:
          result = tan(num1 * M_PI / 180);
          printf("The tangent is: %f\n", result);
          break;
        default:
          printf("Invalid choice\n");
      }
      break;
    case 8:
      printf("Enter a number and a base: ");
      scanf("%f %f", &num1, &num2);
      result = log(num1) / log(num2);
      printf("The logarithm is: %f\n", result);
      break;
    case 9:
      exit(0);
    default:
      printf("Invalid choice\n");
  }

  return 0;
}