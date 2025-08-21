//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char op;
  double n1, n2;
  while (1) {
    printf("Enter operator (+, -, *, /, ^, r, s, t): ");
    scanf(" %c", &op);
    printf("Enter two numbers: ");
    scanf(" %lf %lf", &n1, &n2);
    switch (op) {
      case '+':
        printf("%.2lf + %.2lf = %.2lf\n", n1, n2, n1 + n2);
        break;
      case '-':
        printf("%.2lf - %.2lf = %.2lf\n", n1, n2, n1 - n2);
        break;
      case '*':
        printf("%.2lf * %.2lf = %.2lf\n", n1, n2, n1 * n2);
        break;
      case '/':
        if (n2 == 0)
          printf("Error: Division by zero\n");
        else
          printf("%.2lf / %.2lf = %.2lf\n", n1, n2, n1 / n2);
        break;
      case '^':
        printf("%.2lf ^ %.2lf = %.2lf\n", n1, n2, pow(n1, n2));
        break;
      case 'r':
        printf("Square root of %.2lf is %.2lf\n", n1, sqrt(n1));
        break;
      case 's':
        printf("Sine of %.2lf is %.2lf\n", n1, sin(n1));
        break;
      case 't':
        printf("Tangent of %.2lf is %.2lf\n", n1, tan(n1));
        break;
      default:
        printf("Error: Invalid operator\n");
    }
    printf("Do you want to continue (y/n)? ");
    char choice;
    scanf(" %c", &choice);
    if (choice == 'n')
      break;
  }
  return 0;
}