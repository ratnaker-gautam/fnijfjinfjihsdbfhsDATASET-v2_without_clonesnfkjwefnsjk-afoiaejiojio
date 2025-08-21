//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a custom data type for complex numbers
typedef struct {
  double real;
  double imaginary;
} complex;

// Define a function to add two complex numbers
complex add_complex(complex a, complex b) {
  complex result;
  result.real = a.real + b.real;
  result.imaginary = a.imaginary + b.imaginary;
  return result;
}

// Define a function to subtract two complex numbers
complex subtract_complex(complex a, complex b) {
  complex result;
  result.real = a.real - b.real;
  result.imaginary = a.imaginary - b.imaginary;
  return result;
}

// Define a function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
  complex result;
  result.real = a.real * b.real - a.imaginary * b.imaginary;
  result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
  return result;
}

// Define a function to divide two complex numbers
complex divide_complex(complex a, complex b) {
  complex result;
  double denominator = b.real * b.real + b.imaginary * b.imaginary;
  result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
  result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
  return result;
}

// Define a function to calculate the magnitude of a complex number
double magnitude_complex(complex a) {
  return sqrt(a.real * a.real + a.imaginary * a.imaginary);
}

// Define a function to calculate the argument of a complex number
double argument_complex(complex a) {
  return atan2(a.imaginary, a.real);
}

// Define a function to print a complex number in the form a + bi
void print_complex(complex a) {
  printf("%f + %fi", a.real, a.imaginary);
}

// Define a function to test the complex number operations
void test_complex() {
  complex a = {1.0, 2.0};
  complex b = {3.0, 4.0};

  printf("a = ");
  print_complex(a);
  printf("\nb = ");
  print_complex(b);

  printf("\na + b = ");
  print_complex(add_complex(a, b));

  printf("\na - b = ");
  print_complex(subtract_complex(a, b));

  printf("\na * b = ");
  print_complex(multiply_complex(a, b));

  printf("\na / b = ");
  print_complex(divide_complex(a, b));

  printf("\nMagnitude of a = %.2f\n", magnitude_complex(a));

  printf("Argument of a = %.2f\n", argument_complex(a));
}

int main() {
  test_complex();
  return 0;
}