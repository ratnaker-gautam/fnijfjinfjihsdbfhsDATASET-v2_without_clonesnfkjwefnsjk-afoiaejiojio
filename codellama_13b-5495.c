//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shape shifting
// Scientific Calculator Implementation in a shape shifting style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store the user input
struct user_input {
  double num1;
  double num2;
  char operation;
};

// Function to calculate the result
double calculate_result(struct user_input input) {
  double result;
  switch (input.operation) {
    case '+':
      result = input.num1 + input.num2;
      break;
    case '-':
      result = input.num1 - input.num2;
      break;
    case '*':
      result = input.num1 * input.num2;
      break;
    case '/':
      result = input.num1 / input.num2;
      break;
    case '^':
      result = pow(input.num1, input.num2);
      break;
    case '%':
      result = fmod(input.num1, input.num2);
      break;
    default:
      result = NAN;
  }
  return result;
}

// Function to print the result
void print_result(struct user_input input) {
  printf("Result: %f\n", calculate_result(input));
}

int main() {
  struct user_input input;

  printf("Enter two numbers and an operation (+, -, *, /, ^, %): ");
  scanf("%lf %lf %c", &input.num1, &input.num2, &input.operation);

  print_result(input);

  return 0;
}