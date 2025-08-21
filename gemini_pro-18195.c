//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct _complex {
  double real;
  double imag;
} complex;

complex complex_add(complex a, complex b) {
  complex c;
  c.real = a.real + b.real;
  c.imag = a.imag + b.imag;
  return c;
}

complex complex_subtract(complex a, complex b) {
  complex c;
  c.real = a.real - b.real;
  c.imag = a.imag - b.imag;
  return c;
}

complex complex_multiply(complex a, complex b) {
  complex c;
  c.real = a.real * b.real - a.imag * b.imag;
  c.imag = a.real * b.imag + a.imag * b.real;
  return c;
}

complex complex_divide(complex a, complex b) {
  complex c;
  double denominator = b.real * b.real + b.imag * b.imag;
  c.real = (a.real * b.real + a.imag * b.imag) / denominator;
  c.imag = (a.imag * b.real - a.real * b.imag) / denominator;
  return c;
}

double complex_magnitude(complex a) {
  return sqrt(a.real * a.real + a.imag * a.imag);
}

double complex_angle(complex a) {
  return atan2(a.imag, a.real);
}

complex complex_exponential(complex a) {
  complex c;
  c.real = exp(a.real) * cos(a.imag);
  c.imag = exp(a.real) * sin(a.imag);
  return c;
}

complex complex_logarithm(complex a) {
  complex c;
  c.real = log(complex_magnitude(a));
  c.imag = complex_angle(a);
  return c;
}

complex complex_power(complex a, double b) {
  complex c;
  c.real = pow(complex_magnitude(a), b) * cos(b * complex_angle(a));
  c.imag = pow(complex_magnitude(a), b) * sin(b * complex_angle(a));
  return c;
}

complex complex_root(complex a, double n) {
  complex c;
  c.real = pow(complex_magnitude(a), 1 / n) * cos(complex_angle(a) / n);
  c.imag = pow(complex_magnitude(a), 1 / n) * sin(complex_angle(a) / n);
  return c;
}

int main() {
  complex a, b, c;
  char op;
  double x;

  printf("Enter a complex number in the form a+bi: ");
  scanf("%lf+%lfi", &a.real, &a.imag);

  printf("Enter an operator (+, -, *, /, ^, r): ");
  scanf(" %c", &op);

  switch (op) {
    case '+':
      printf("Enter another complex number: ");
      scanf("%lf+%lfi", &b.real, &b.imag);
      c = complex_add(a, b);
      break;
    case '-':
      printf("Enter another complex number: ");
      scanf("%lf+%lfi", &b.real, &b.imag);
      c = complex_subtract(a, b);
      break;
    case '*':
      printf("Enter another complex number: ");
      scanf("%lf+%lfi", &b.real, &b.imag);
      c = complex_multiply(a, b);
      break;
    case '/':
      printf("Enter another complex number: ");
      scanf("%lf+%lfi", &b.real, &b.imag);
      c = complex_divide(a, b);
      break;
    case '^':
      printf("Enter a real number for the exponent: ");
      scanf("%lf", &x);
      c = complex_power(a, x);
      break;
    case 'r':
      printf("Enter a real number for the nth root: ");
      scanf("%lf", &x);
      c = complex_root(a, x);
      break;
    default:
      printf("Invalid operator.\n");
      return 1;
  }

  printf("Result: %lf+%lfi\n", c.real, c.imag);

  return 0;
}