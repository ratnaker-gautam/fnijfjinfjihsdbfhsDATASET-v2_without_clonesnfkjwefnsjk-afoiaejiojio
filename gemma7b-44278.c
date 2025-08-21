//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DIGIT 16

typedef struct Complex {
  double re;
  double im;
} Complex;

Complex complex_add(Complex a, Complex b) {
  Complex c;
  c.re = a.re + b.re;
  c.im = a.im + b.im;
  return c;
}

Complex complex_sub(Complex a, Complex b) {
  Complex c;
  c.re = a.re - b.re;
  c.im = a.im - b.im;
  return c;
}

Complex complex_mul(Complex a, Complex b) {
  Complex c;
  c.re = a.re * b.re - a.im * b.im;
  c.im = a.re * b.im + a.im * b.re;
  return c;
}

Complex complex_div(Complex a, Complex b) {
  Complex c;
  double mag = sqrt(b.re * b.re + b.im * b.im);
  c.re = (a.re * b.re + a.im * b.im) / mag;
  c.im = (a.im * b.re - a.re * b.im) / mag;
  return c;
}

void display_complex(Complex z) {
  printf("%f + %fi", z.re, z.im);
}

int main() {
  Complex a, b, c;
  a.re = 3.141592653;
  a.im = 0;
  b.re = 2.0;
  b.im = 1.0;

  c = complex_add(a, b);
  display_complex(c);

  c = complex_sub(a, b);
  display_complex(c);

  c = complex_mul(a, b);
  display_complex(c);

  c = complex_div(a, b);
  display_complex(c);

  return 0;
}