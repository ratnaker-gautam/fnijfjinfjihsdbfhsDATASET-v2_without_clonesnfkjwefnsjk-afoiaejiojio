//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

#define MAX_DIGITS 1024

typedef struct Complex {
  double re, im;
} Complex;

double roundToNearest(double num, int digits) {
  double factor = pow(10, digits);
  return floor(num * factor) / factor;
}

Complex complex_add(Complex a, Complex b) {
  Complex c;
  c.re = roundToNearest(a.re + b.re, MAX_DIGITS) + 0.0;
  c.im = roundToNearest(a.im + b.im, MAX_DIGITS) + 0.0;
  return c;
}

Complex complex_sub(Complex a, Complex b) {
  Complex c;
  c.re = roundToNearest(a.re - b.re, MAX_DIGITS) + 0.0;
  c.im = roundToNearest(a.im - b.im, MAX_DIGITS) + 0.0;
  return c;
}

Complex complex_mul(Complex a, Complex b) {
  Complex c;
  c.re = roundToNearest(a.re * b.re - a.im * b.im, MAX_DIGITS) + 0.0;
  c.im = roundToNearest(a.re * b.im + a.im * b.re, MAX_DIGITS) + 0.0;
  return c;
}

Complex complex_div(Complex a, Complex b) {
  Complex c;
  c.re = roundToNearest((a.re * b.re + a.im * b.im) / (b.re * b.re + b.im * b.im), MAX_DIGITS) + 0.0;
  c.im = roundToNearest((a.im * b.re - a.re * b.im) / (b.re * b.re + b.im * b.im), MAX_DIGITS) + 0.0;
  return c;
}

int main() {
  Complex a, b, c;
  a.re = 3.141592653;
  a.im = 0.0;
  b.re = 2.0;
  b.im = 0.0;

  c = complex_add(a, b);
  printf("c = %.10f + %.10fi\n", c.re, c.im);

  c = complex_sub(a, b);
  printf("c = %.10f + %.10fi\n", c.re, c.im);

  c = complex_mul(a, b);
  printf("c = %.10f + %.10fi\n", c.re, c.im);

  c = complex_div(a, b);
  printf("c = %.10f + %.10fi\n", c.re, c.im);

  return 0;
}