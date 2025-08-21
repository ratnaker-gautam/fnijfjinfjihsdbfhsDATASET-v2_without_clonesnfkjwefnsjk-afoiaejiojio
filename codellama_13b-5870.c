//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Declare a struct to hold the calculation options
typedef struct {
  char op;
  double num1;
  double num2;
} CalcOptions;

// Define the calculation function
double calculate(CalcOptions options) {
  double result = 0;

  switch (options.op) {
    case '+':
      result = options.num1 + options.num2;
      break;
    case '-':
      result = options.num1 - options.num2;
      break;
    case '*':
      result = options.num1 * options.num2;
      break;
    case '/':
      result = options.num1 / options.num2;
      break;
    case '^':
      result = pow(options.num1, options.num2);
      break;
    case '%':
      result = fmod(options.num1, options.num2);
      break;
    default:
      printf("Invalid operator\n");
      return 0;
  }

  return result;
}

// Define the main function
int main() {
  CalcOptions options;
  double result;

  // Get the calculation options from the user
  printf("Enter the operator (+, -, *, /, ^, %): ");
  scanf("%c", &options.op);
  printf("Enter the first number: ");
  scanf("%lf", &options.num1);
  printf("Enter the second number: ");
  scanf("%lf", &options.num2);

  // Calculate the result
  result = calculate(options);

  // Print the result
  printf("The result is: %lf\n", result);

  return 0;
}