//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double roundUp(double num, int decimalPlaces) {
  double factor = pow(10, decimalPlaces);
  num = num * factor + 0.5;
  num = num / factor;
  return num;
}

int main() {
  double num1, num2, result, exponent;
  char operator;

  // Get the operator
  printf("Enter an operator (+, -, *, /, ^): ");
  scanf("%c", &operator);

  // Get the first number
  printf("Enter the first number: ");
  scanf("%lf", &num1);

  // Get the second number
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Calculate the result
  switch (operator) {
    case '+':
      result = num1 + num2;
      break;
    case '-':
      result = num1 - num2;
      break;
    case '*':
      result = num1 * num2;
      break;
    case '/':
      result = num1 / num2;
      break;
    case '^':
      result = pow(num1, num2);
      break;
    default:
      printf("Invalid operator.\n");
      return 1;
  }

  // Round up the result to the specified decimal places
  exponent = (int)log10(result) - (int)log10(floor(result));
  result = roundUp(result, (int)exponent);

  // Print the result
  printf("The result is: %.10lf\n", result);

  return 0;
}