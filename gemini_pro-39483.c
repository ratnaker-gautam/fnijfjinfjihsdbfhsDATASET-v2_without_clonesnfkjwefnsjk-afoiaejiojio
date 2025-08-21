//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  double real;
  double imaginary;
} complex;

complex complex_add(complex a, complex b) {
  complex result;
  result.real = a.real + b.real;
  result.imaginary = a.imaginary + b.imaginary;
  return result;
}

complex complex_subtract(complex a, complex b) {
  complex result;
  result.real = a.real - b.real;
  result.imaginary = a.imaginary - b.imaginary;
  return result;
}

complex complex_multiply(complex a, complex b) {
  complex result;
  result.real = a.real * b.real - a.imaginary * b.imaginary;
  result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
  return result;
}

complex complex_divide(complex a, complex b) {
  complex result;
  double denominator = b.real * b.real + b.imaginary * b.imaginary;
  result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
  result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
  return result;
}

complex complex_power(complex a, double b) {
  complex result;
  double r = sqrt(a.real * a.real + a.imaginary * a.imaginary);
  double theta = atan2(a.imaginary, a.real);
  result.real = pow(r, b) * cos(b * theta);
  result.imaginary = pow(r, b) * sin(b * theta);
  return result;
}

complex complex_log(complex a) {
  complex result;
  double r = sqrt(a.real * a.real + a.imaginary * a.imaginary);
  double theta = atan2(a.imaginary, a.real);
  result.real = log(r);
  result.imaginary = theta;
  return result;
}

int main() {
  printf("Welcome to the Cyberpunk Scientific Calculator.\n");
  printf("Enter your commands in the following format:\n");
  printf("<operation> <operand1> <operand2>\n");
  printf("Where <operation> is one of the following:\n");
  printf("add, subtract, multiply, divide, power, log\n");
  printf("And <operand> is a complex number in the following format:\n");
  printf("<real> <imaginary>\n");
  printf("For example, to add two complex numbers:\n");
  printf("add 1.0 2.0 3.0 4.0\n");
  printf("Or to calculate the power of a complex number:\n");
  printf("power 1.0 2.0 3.0\n");
  printf("Enter 'quit' to exit.\n");

  char input[100];
  while (1) {
    printf("> ");
    fgets(input, 100, stdin);
    if (strcmp(input, "quit\n") == 0) {
      break;
    }

    char operation[10];
    double operand1_real, operand1_imaginary;
    double operand2_real, operand2_imaginary;
    sscanf(input, "%s %lf %lf %lf %lf", operation, &operand1_real, &operand1_imaginary, &operand2_real, &operand2_imaginary);

    complex operand1 = {operand1_real, operand1_imaginary};
    complex operand2 = {operand2_real, operand2_imaginary};

    complex result;
    if (strcmp(operation, "add") == 0) {
      result = complex_add(operand1, operand2);
    } else if (strcmp(operation, "subtract") == 0) {
      result = complex_subtract(operand1, operand2);
    } else if (strcmp(operation, "multiply") == 0) {
      result = complex_multiply(operand1, operand2);
    } else if (strcmp(operation, "divide") == 0) {
      result = complex_divide(operand1, operand2);
    } else if (strcmp(operation, "power") == 0) {
      result = complex_power(operand1, operand2_real);
    } else if (strcmp(operation, "log") == 0) {
      result = complex_log(operand1);
    } else {
      printf("Invalid operation.\n");
      continue;
    }

    printf("Result: %f + %fi\n", result.real, result.imaginary);
  }

  return 0;
}