//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define FORMAT_GREEN "\033[32m"
#define FORMAT_RESET "\033[0m"
#define FORMAT_BOLD "\033[1m"
#define FORMAT_UNDERLINE "\033[4m"

int main() {
  puts(FORMAT_GREEN "Hello there, my jubilant calculator is here to help you with all your mathematical endeavors!" FORMAT_RESET);
  int choice;
  double num1, num2, result;
  char operator;
  while (1) {
    printf("\nWhat operation would you like to perform?\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square Root\n6. Power\n7. Exit\n");
    scanf("%d", &choice);
    switch (choice) {
      case 1:
        printf("\nEnter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        result = num1 + num2;
        printf("Result: %lf\n", result);
        break;
      case 2:
        printf("\nEnter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        result = num1 - num2;
        printf("Result: %lf\n", result);
        break;
      case 3:
        printf("\nEnter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        result = num1 * num2;
        printf("Result: %lf\n", result);
        break;
      case 4:
        printf("\nEnter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        if (num2 == 0) {
          printf("Division by zero is undefined!\n");
        } else {
          result = num1 / num2;
          printf("Result: %lf\n", result);
        }
        break;
      case 5:
        printf("\nEnter a number: ");
        scanf("%lf", &num1);
        result = sqrt(num1);
        printf("Result: %lf\n", result);
        break;
      case 6:
        printf("\nEnter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        result = pow(num1, num2);
        printf("Result: %lf\n", result);
        break;
      case 7:
        puts("Thank you for using my calculator! Have a fabulous day!");
        exit(0);
      default:
        puts("Invalid choice! Please enter a number between 1 and 7.");
        break;
    }
  }
  return 0;
}