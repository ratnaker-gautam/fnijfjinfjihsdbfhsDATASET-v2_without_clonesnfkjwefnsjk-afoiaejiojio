//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  printf("Hey there, I'm your super smart scientific calculator!\n");
  printf("I can handle all your mathy needs, so let's get started!\n\n");

  // Variables to store user input
  char operation;
  double num1, num2;

  // Get the user's input
  printf("What operation would you like to perform? (+, -, *, /, ^, sqrt, sin, cos, tan): ");
  scanf(" %c", &operation);
  printf("Enter the first number: ");
  scanf(" %lf", &num1);
  if (operation != 's' && operation != 'c' && operation != 't') {
    printf("Enter the second number: ");
    scanf(" %lf", &num2);
  }

  // Perform the calculation based on the user's input
  double result;
  switch (operation) {
    case '+':
      result = num1 + num2;
      printf("%.2lf + %.2lf = %.2lf\n", num1, num2, result);
      break;
    case '-':
      result = num1 - num2;
      printf("%.2lf - %.2lf = %.2lf\n", num1, num2, result);
      break;
    case '*':
      result = num1 * num2;
      printf("%.2lf * %.2lf = %.2lf\n", num1, num2, result);
      break;
    case '/':
      if (num2 == 0) {
        printf("Error: Division by zero is undefined.\n");
      } else {
        result = num1 / num2;
        printf("%.2lf / %.2lf = %.2lf\n", num1, num2, result);
      }
      break;
    case '^':
      result = pow(num1, num2);
      printf("%.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
      break;
    case 's':
      result = sqrt(num1);
      printf("sqrt(%.2lf) = %.2lf\n", num1, result);
      break;
    case 'c':
      result = cos(num1);
      printf("cos(%.2lf) = %.2lf\n", num1, result);
      break;
    case 't':
      result = tan(num1);
      printf("tan(%.2lf) = %.2lf\n", num1, result);
      break;
    default:
      printf("Error: Invalid operation.\n");
  }

  printf("Ta-da! Your answer is %.2lf.\n", result);
  printf("Hope I could be of assistance! Feel free to ask me anything else you need.\n");

  return 0;
}