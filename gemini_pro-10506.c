//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define complex data type
typedef struct {double re, im;} complex;

// Custom macros
#define CEXP(x) exp(I*x)
#define CNORM2(x) (x.re*x.re + x.im*x.im)

// Global variables
complex I = {0, 1};

// Function prototypes
void print_complex(complex z);
complex add_complex(complex z1, complex z2);
complex sub_complex(complex z1, complex z2);
complex mul_complex(complex z1, complex z2);
complex div_complex(complex z1, complex z2);
complex conj_complex(complex z);

// Main function
int main()
{
  // Declare variables
  complex z1, z2, result;
  char op;

  // Get input from user
  printf("Enter two complex numbers (in rectangular form): ");
  scanf("%lf %lf %lf %lf", &z1.re, &z1.im, &z2.re, &z2.im);
  printf("Enter an operator (+, -, *, /): ");
  scanf(" %c", &op);

  // Perform the operation
  switch (op)
  {
    case '+': result = add_complex(z1, z2); break;
    case '-': result = sub_complex(z1, z2); break;
    case '*': result = mul_complex(z1, z2); break;
    case '/': result = div_complex(z1, z2); break;
    default: printf("Invalid operator!\n"); return 1;
  }

  // Print the result
  printf("Result: ");
  print_complex(result);
  printf("\n");

  // Compute and print the magnitude of the result
  printf("Magnitude of the result: %.2f\n", sqrt(CNORM2(result)));

  return 0;
}

// Function to print a complex number
void print_complex(complex z)
{
  printf("(%.2f, %.2f)", z.re, z.im);
}

// Function to add two complex numbers
complex add_complex(complex z1, complex z2)
{
  complex result;
  result.re = z1.re + z2.re;
  result.im = z1.im + z2.im;
  return result;
}

// Function to subtract two complex numbers
complex sub_complex(complex z1, complex z2)
{
  complex result;
  result.re = z1.re - z2.re;
  result.im = z1.im - z2.im;
  return result;
}

// Function to multiply two complex numbers
complex mul_complex(complex z1, complex z2)
{
  complex result;
  result.re = z1.re*z2.re - z1.im*z2.im;
  result.im = z1.re*z2.im + z1.im*z2.re;
  return result;
}

// Function to divide two complex numbers
complex div_complex(complex z1, complex z2)
{
  complex result;
  double denom = CNORM2(z2);
  result.re = (z1.re*z2.re + z1.im*z2.im) / denom;
  result.im = (z1.im*z2.re - z1.re*z2.im) / denom;
  return result;
}

// Function to compute the conjugate of a complex number
complex conj_complex(complex z)
{
  z.im = -z.im;
  return z;
}