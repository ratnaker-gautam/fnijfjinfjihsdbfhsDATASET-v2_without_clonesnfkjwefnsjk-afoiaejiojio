//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main() {
  // Declare variables
  char op;
  double num1, num2;
  int i;

  // Print welcome message
  printf("Welcome to the Scientific Calculator!\n");

  // Get user input
  while (1) {
    printf("Enter an operation (+, -, *, /, %, ^, sqrt, !, sin, cos, tan, asin, acos, atan, log, pow): ");
    scanf(" %c", &op);

    // Perform the operation
    switch (op) {
      case '+':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", num1 + num2);
        break;
      case '-':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", num1 - num2);
        break;
      case '*':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", num1 * num2);
        break;
      case '/':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", num1 / num2);
        break;
      case '%':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", (int)num1 % (int)num2);
        break;
      case '^':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", pow(num1, num2));
        break;
      case 's':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", sqrt(num1));
        break;
      case '!':
        printf("Enter a number: ");
        scanf("%d", &i);
        printf("Result: %d\n", factorial(i));
        break;
      case 'i':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", sin(num1));
        break;
      case 'c':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", cos(num1));
        break;
      case 't':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", tan(num1));
        break;
      case 'a':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", asin(num1));
        break;
      case 'o':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", acos(num1));
        break;
      case 'n':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", atan(num1));
        break;
      case 'l':
        printf("Enter a number: ");
        scanf("%lf", &num1);
        printf("Result: %lf\n", log(num1));
        break;
      case 'p':
        printf("Enter two numbers: ");
        scanf("%lf %lf", &num1, &num2);
        printf("Result: %lf\n", pow(num1, num2));
        break;
      default:
        printf("Invalid operation!\n");
        break;
    }

    // Prompt the user to continue or exit
    printf("Continue (y/n)? ");
    char choice;
    scanf(" %c", &choice);
    if (choice == 'n') {
      break;
    }
  }

  // Print goodbye message
  printf("Goodbye!\n");

  return 0;
}

// Factorial function
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}