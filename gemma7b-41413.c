//Gemma-7B DATASET v1.0 Category: Digital signal processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct Complex {
  float real;
  float img;
} Complex;

Complex c_add(Complex a, Complex b) {
  Complex c;
  c.real = a.real + b.real;
  c.img = a.img + b.img;
  return c;
}

Complex c_mult(Complex a, Complex b) {
  Complex c;
  c.real = a.real * b.real - a.img * b.img;
  c.img = a.real * b.img + a.img * b.real;
  return c;
}

int main() {
  int i;
  Complex x[BUFFER_SIZE];
  Complex h[BUFFER_SIZE];
  Complex y[BUFFER_SIZE];

  // Generate a complex exponential decay filter
  for (i = 0; i < BUFFER_SIZE; i++) {
    h[i].real = exp(-0.05 * i);
    h[i].img = 0;
  }

  // Generate a complex sinusoid signal
  for (i = 0; i < BUFFER_SIZE; i++) {
    x[i].real = sin(2 * M_PI * 1000 * i / SAMPLE_RATE);
    x[i].img = 0;
  }

  // Apply the filter
  for (i = 0; i < BUFFER_SIZE; i++) {
    y[i] = c_mult(h[i], x[i]);
  }

  // Print the results
  for (i = 0; i < BUFFER_SIZE; i++) {
    printf("%f, %f\n", y[i].real, y[i].img);
  }

  return 0;
}