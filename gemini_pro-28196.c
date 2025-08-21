//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: peaceful
#include <stdio.h>
#include <math.h>

int main() {
  int choice;
  float num1, num2, result;
  char op;

  printf("Peaceful Scientific Calculator\n");
  printf("-----------------------------\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Square Root\n");
  printf("6. Power\n");
  printf("7. Logarithm\n");
  printf("8. Trigonometry\n");
  printf("Enter your choice: ");
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 + num2;
      printf("Result: %f\n", result);
      break;
    case 2:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 - num2;
      printf("Result: %f\n", result);
      break;
    case 3:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = num1 * num2;
      printf("Result: %f\n", result);
      break;
    case 4:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      if (num2 == 0) {
        printf("Error: Division by zero\n");
      } else {
        result = num1 / num2;
        printf("Result: %f\n", result);
      }
      break;
    case 5:
      printf("Enter a number: ");
      scanf("%f", &num1);
      if (num1 < 0) {
        printf("Error: Square root of negative number\n");
      } else {
        result = sqrt(num1);
        printf("Result: %f\n", result);
      }
      break;
    case 6:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      result = pow(num1, num2);
      printf("Result: %f\n", result);
      break;
    case 7:
      printf("Enter two numbers: ");
      scanf("%f %f", &num1, &num2);
      if (num1 <= 0) {
        printf("Error: Logarithm of non-positive number\n");
      } else {
        result = log10(num1) / log10(num2);
        printf("Result: %f\n", result);
      }
      break;
    case 8:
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
          printf("Sine: %f\n", result);
          break;
        case 2:
          result = cos(num1 * M_PI / 180);
          printf("Cosine: %f\n", result);
          break;
        case 3:
          result = tan(num1 * M_PI / 180);
          printf("Tangent: %f\n", result);
          break;
        default:
          printf("Invalid choice\n");
      }
      break;
    default:
      printf("Invalid choice\n");
  }

  return 0;
}