//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {
  // Define some complex numbers
  complex double z1 = 1 + 2i;
  complex double z2 = 3 - 4i;

  // Perform some basic operations
  complex double sum = z1 + z2;
  complex double difference = z1 - z2;
  complex double product = z1 * z2;
  complex double quotient = z1 / z2;

  // Print the results
  printf("The sum of z1 and z2 is: %.2f + %.2fi\n", creal(sum), cimag(sum));
  printf("The difference of z1 and z2 is: %.2f + %.2fi\n", creal(difference), cimag(difference));
  printf("The product of z1 and z2 is: %.2f + %.2fi\n", creal(product), cimag(product));
  printf("The quotient of z1 and z2 is: %.2f + %.2fi\n", creal(quotient), cimag(quotient));

  // Calculate the magnitude and phase of z1
  double magnitude = cabs(z1);
  double phase = carg(z1);

  // Print the results
  printf("The magnitude of z1 is: %.2f\n", magnitude);
  printf("The phase of z1 is: %.2f radians\n", phase);

  // Calculate the exponential of z1
  complex double exponential = cexp(z1);

  // Print the result
  printf("The exponential of z1 is: %.2f + %.2fi\n", creal(exponential), cimag(exponential));

  // Calculate the logarithm of z1
  complex double logarithm = clog(z1);

  // Print the result
  printf("The logarithm of z1 is: %.2f + %.2fi\n", creal(logarithm), cimag(logarithm));

  // Calculate the square root of z1
  complex double square_root = csqrt(z1);

  // Print the result
  printf("The square root of z1 is: %.2f + %.2fi\n", creal(square_root), cimag(square_root));

  return 0;
}