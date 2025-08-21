//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex data type
typedef struct {
  double real;
  double imag;
} complex_t;

// Create a complex number
complex_t create_complex(double real, double imag) {
  complex_t c;
  c.real = real;
  c.imag = imag;
  return c;
}

// Add two complex numbers
complex_t add_complex(complex_t a, complex_t b) {
  complex_t c;
  c.real = a.real + b.real;
  c.imag = a.imag + b.imag;
  return c;
}

// Subtract two complex numbers
complex_t subtract_complex(complex_t a, complex_t b) {
  complex_t c;
  c.real = a.real - b.real;
  c.imag = a.imag - b.imag;
  return c;
}

// Multiply two complex numbers
complex_t multiply_complex(complex_t a, complex_t b) {
  complex_t c;
  c.real = a.real * b.real - a.imag * b.imag;
  c.imag = a.real * b.imag + a.imag * b.real;
  return c;
}

// Divide two complex numbers
complex_t divide_complex(complex_t a, complex_t b) {
  complex_t c;
  double denominator = b.real * b.real + b.imag * b.imag;
  c.real = (a.real * b.real + a.imag * b.imag) / denominator;
  c.imag = (a.imag * b.real - a.real * b.imag) / denominator;
  return c;
}

// Calculate the magnitude of a complex number
double magnitude_complex(complex_t c) {
  return sqrt(c.real * c.real + c.imag * c.imag);
}

// Calculate the argument of a complex number
double argument_complex(complex_t c) {
  return atan2(c.imag, c.real);
}

// Print a complex number
void print_complex(complex_t c) {
  printf("(%f, %f)\n", c.real, c.imag);
}

int main() {
  // Create two complex numbers
  complex_t a = create_complex(1, 2);
  complex_t b = create_complex(3, 4);

  // Add the two complex numbers
  complex_t c = add_complex(a, b);
  print_complex(c);  // Output: (4, 6)

  // Subtract the two complex numbers
  c = subtract_complex(a, b);
  print_complex(c);  // Output: (-2, -2)

  // Multiply the two complex numbers
  c = multiply_complex(a, b);
  print_complex(c);  // Output: (-5, 10)

  // Divide the two complex numbers
  c = divide_complex(a, b);
  print_complex(c);  // Output: (0.44, 0.08)

  // Calculate the magnitude of a complex number
  double magnitude = magnitude_complex(a);
  printf("Magnitude: %f\n", magnitude);  // Output: 2.236068

  // Calculate the argument of a complex number
  double argument = argument_complex(a);
  printf("Argument: %f\n", argument);  // Output: 1.107149

  return 0;
}