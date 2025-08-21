//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  int choice;
  double num1, num2, result;

  printf("Welcome to the Scientific Calculator!\n");
  printf("----------------------------------\n");

  while (1) {
    printf("\nWhat operation would you like to perform?\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Logarithm\n");
    printf("7. Trigonometry\n");
    printf("8. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = num1 + num2;
      printf("Result: %lf\n", result);
      break;

    case 2:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = num1 - num2;
      printf("Result: %lf\n", result);
      break;

    case 3:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = num1 * num2;
      printf("Result: %lf\n", result);
      break;

    case 4:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      if (num2 == 0) {
        printf("Division by zero is undefined!\n");
      } else {
        result = num1 / num2;
        printf("Result: %lf\n", result);
      }
      break;

    case 5:
      printf("Enter a number and an exponent: ");
      scanf("%lf %lf", &num1, &num2);
      result = pow(num1, num2);
      printf("Result: %lf\n", result);
      break;

    case 6:
      printf("Enter a number: ");
      scanf("%lf", &num1);
      result = log(num1);
      printf("Result: %lf\n", result);
      break;

    case 7:
      int trigChoice;
      double angle;

      printf("Enter an angle in degrees: ");
      scanf("%lf", &angle);

      printf("Which trigonometric function would you like to use?\n");
      printf("1. Sine\n");
      printf("2. Cosine\n");
      printf("3. Tangent\n");
      printf("Enter your choice: ");
      scanf("%d", &trigChoice);

      switch (trigChoice) {
      case 1:
        result = sin(angle * M_PI / 180);
        printf("Result: %lf\n", result);
        break;

      case 2:
        result = cos(angle * M_PI / 180);
        printf("Result: %lf\n", result);
        break;

      case 3:
        result = tan(angle * M_PI / 180);
        printf("Result: %lf\n", result);
        break;
      }
      break;

    case 8:
      printf("Goodbye!\n");
      return 0;

    default:
      printf("Invalid choice!\n");
    }
  }
  return 0;
}