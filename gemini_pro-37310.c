//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  char op;
  double num1, num2;
  int flag = 0;

  printf("** Scientific Calculator **\n\n");

  while (flag == 0) {
    printf("Enter an operator (+, -, *, /, %, ^, sqrt, pow, sin, cos, tan): ");
    scanf(" %c", &op);

    printf("Enter two numbers: ");
    scanf(" %lf %lf", &num1, &num2);

    switch (op) {
      case '+':
        printf("Result: %lf\n\n", num1 + num2);
        break;
      case '-':
        printf("Result: %lf\n\n", num1 - num2);
        break;
      case '*':
        printf("Result: %lf\n\n", num1 * num2);
        break;
      case '/':
        if (num2 == 0) {
          printf("Error: Division by zero\n\n");
        } else {
          printf("Result: %lf\n\n", num1 / num2);
        }
        break;
      case '%':
        if (num2 == 0) {
          printf("Error: Division by zero\n\n");
        } else {
          printf("Result: %lf\n\n", fmod(num1, num2));
        }
        break;
      case '^':
        printf("Result: %lf\n\n", pow(num1, num2));
        break;
      case 's':
      case 'S':
        printf("Result: %lf\n\n", sqrt(num1));
        break;
      case 'p':
      case 'P':
        printf("Result: %lf\n\n", pow(num1, num2));
        break;
      case 'n':
      case 'N':
        printf("Result: %lf\n\n", sin(num1));
        break;
      case 'c':
      case 'C':
        printf("Result: %lf\n\n", cos(num1));
        break;
      case 't':
      case 'T':
        printf("Result: %lf\n\n", tan(num1));
        break;
      default:
        printf("Invalid operator\n\n");
    }

    printf("Do you want to continue (y/n)? ");
    scanf(" %c", &op);

    if (op == 'n' || op == 'N') {
      flag = 1;
    }
  }

  printf("\nGoodbye!\n");

  return 0;
}