//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  int choice;
  double num1, num2, result;
  char op;
  // Ephemeral: Display a fading message
  printf("\n** Scientific Calculator **\n");
  for (int i = 0; i < 30; i++) {
    printf("~");
  }
  printf("\n");
  // Loop until the user exits
  while (1) {
    // Ephemeral: Dimming the prompt
    printf("\nChoose an operation (1-8, 0 to exit): ");
    printf("\n\e[2m1. Addition\t2. Subtraction\t3. Multiplication\n");
    printf("\e[2m4. Division\t5. Power (x^y)\t6. Square Root\n");
    printf("\e[2m7. Logarithm (log10)\t8. Trigonometry (sin, cos, tan)\n\e[0m");
    // Get the user's choice
    scanf("%d", &choice);
    // Exit if the user chooses 0
    if (choice == 0) {
      printf("\nExiting...\n");
      break;
    }
    // Get the numbers
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    // Perform the operation
    switch (choice) {
      case 1:
        result = num1 + num2;
        printf("Result: %.2lf\n", result);
        break;
      case 2:
        result = num1 - num2;
        printf("Result: %.2lf\n", result);
        break;
      case 3:
        result = num1 * num2;
        printf("Result: %.2lf\n", result);
        break;
      case 4:
        if (num2 == 0) {
          printf("Division by zero is undefined.\n");
        } else {
          result = num1 / num2;
          printf("Result: %.2lf\n", result);
        }
        break;
      case 5:
        result = pow(num1, num2);
        printf("Result: %.2lf\n", result);
        break;
      case 6:
        if (num1 < 0) {
          printf("Square root of a negative number is undefined.\n");
        } else {
          result = sqrt(num1);
          printf("Result: %.2lf\n", result);
        }
        break;
      case 7:
        if (num1 <= 0) {
          printf("Logarithm of a non-positive number is undefined.\n");
        } else {
          result = log10(num1);
          printf("Result: %.2lf\n", result);
        }
        break;
      case 8:
        printf("Enter an operation (sin, cos, tan): ");
        scanf(" %c", &op);
        switch (op) {
          case 's':
          case 'S':
            result = sin(num1);
            printf("Result: %.2lf\n", result);
            break;
          case 'c':
          case 'C':
            result = cos(num1);
            printf("Result: %.2lf\n", result);
            break;
          case 't':
          case 'T':
            result = tan(num1);
            printf("Result: %.2lf\n", result);
            break;
          default:
            printf("Invalid operation.\n");
            break;
        }
        break;
      default:
        printf("Invalid choice.\n");
        break;
    }
  }
  return 0;
}