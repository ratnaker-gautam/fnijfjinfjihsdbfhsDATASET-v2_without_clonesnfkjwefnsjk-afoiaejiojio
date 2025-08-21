//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to get the user's input
double get_input() {
  double input;
  printf("Enter a number: ");
  scanf("%lf", &input);
  return input;
}

// Function to add two numbers
double add(double a, double b) {
  return a + b;
}

// Function to subtract two numbers
double subtract(double a, double b) {
  return a - b;
}

// Function to multiply two numbers
double multiply(double a, double b) {
  return a * b;
}

// Function to divide two numbers
double divide(double a, double b) {
  if (b == 0) {
    printf("Error: division by zero\n");
    return NAN;
  } else {
    return a / b;
  }
}

// Function to calculate the square root of a number
double square_root(double a) {
  return sqrt(a);
}

// Function to calculate the power of a number
double power(double a, double b) {
  return pow(a, b);
}

// Function to calculate the sine of a number
double sine(double a) {
  return sin(a);
}

// Function to calculate the cosine of a number
double cosine(double a) {
  return cos(a);
}

// Function to calculate the tangent of a number
double tangent(double a) {
  return tan(a);
}

// Function to print the result
void print_result(double result) {
  printf("Result: %lf\n", result);
}

// Main function
int main() {
  // Get the user's input
  double a = get_input();
  double b = get_input();

  // Perform the operation
  double result;
  char operation;
  printf("Enter an operation (+, -, *, /, sqrt, pow, sin, cos, tan): ");
  scanf(" %c", &operation);
  switch (operation) {
    case '+':
      result = add(a, b);
      break;
    case '-':
      result = subtract(a, b);
      break;
    case '*':
      result = multiply(a, b);
      break;
    case '/':
      result = divide(a, b);
      break;
    case 's':
      result = square_root(a);
      break;
    case 'p':
      result = power(a, b);
      break;
    case 'i':
      result = sine(a);
      break;
    case 'o':
      result = cosine(a);
      break;
    case 't':
      result = tangent(a);
      break;
    default:
      printf("Invalid operation\n");
      return 1;
  }

  // Print the result
  print_result(result);

  return 0;
}