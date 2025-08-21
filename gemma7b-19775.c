//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store complex numbers
typedef struct Complex {
  double real;
  double imag;
} Complex;

// Function to add two complex numbers
Complex addComplex(Complex a, Complex b) {
  Complex c;
  c.real = a.real + b.real;
  c.imag = a.imag + b.imag;
  return c;
}

// Function to subtract two complex numbers
Complex subtractComplex(Complex a, Complex b) {
  Complex c;
  c.real = a.real - b.real;
  c.imag = a.imag - b.imag;
  return c;
}

// Function to multiply two complex numbers
Complex multiplyComplex(Complex a, Complex b) {
  Complex c;
  c.real = a.real * b.real - a.imag * b.imag;
  c.imag = a.real * b.imag + b.real * a.imag;
  return c;
}

int main() {
  // Create two complex numbers
  Complex a;
  a.real = 5.0;
  a.imag = 3.0;

  Complex b;
  b.real = 2.0;
  b.imag = 4.0;

  // Add the two complex numbers
  Complex c = addComplex(a, b);

  // Subtract the two complex numbers
  Complex d = subtractComplex(a, b);

  // Multiply the two complex numbers
  Complex e = multiplyComplex(a, b);

  // Print the results
  printf("The sum of a and b is: %.2f + %.2fi\n", c.real, c.imag);
  printf("The difference of a and b is: %.2f + %.2fi\n", d.real, d.imag);
  printf("The product of a and b is: %.2f + %.2fi\n", e.real, e.imag);

  return 0;
}