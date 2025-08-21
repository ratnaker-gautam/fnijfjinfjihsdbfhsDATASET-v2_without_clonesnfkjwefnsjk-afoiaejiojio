//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Declare variables.
  double num1, num2;
  char op;

  // Get input from the user.
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the second number: ");
  scanf("%lf", &num2);
  printf("Enter the operator: ");
  scanf(" %c", &op);

  // Perform the calculation.
  switch (op) {
    case '+':
      printf("The sum of %lf and %lf is %lf.\n", num1, num2, num1 + num2);
      break;
    case '-':
      printf("The difference of %lf and %lf is %lf.\n", num1, num2, num1 - num2);
      break;
    case '*':
      printf("The product of %lf and %lf is %lf.\n", num1, num2, num1 * num2);
      break;
    case '/':
      if (num2 == 0) {
        printf("Error: cannot divide by zero.\n");
      } else {
        printf("The quotient of %lf and %lf is %lf.\n", num1, num2, num1 / num2);
      }
      break;
    case '%':
      printf("The remainder of %lf divided by %lf is %lf.\n", num1, num2, fmod(num1, num2));
      break;
    case '^':
      printf("The power of %lf to the %lf is %lf.\n", num1, num2, pow(num1, num2));
      break;
    case 's':
      printf("The sine of %lf is %lf.\n", num1, sin(num1));
      break;
    case 'c':
      printf("The cosine of %lf is %lf.\n", num1, cos(num1));
      break;
    case 't':
      printf("The tangent of %lf is %lf.\n", num1, tan(num1));
      break;
    case 'l':
      printf("The natural logarithm of %lf is %lf.\n", num1, log(num1));
      break;
    case 'e':
      printf("The exponential of %lf is %lf.\n", num1, exp(num1));
      break;
    default:
      printf("Invalid operator.\n");
      break;
  }

  return 0;
}