//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdlib.h>
#include <complex.h>

#define MAX_ITERATIONS 255
#define DIM 1024

typedef struct Complex {
  double re;
  double im;
} Complex;

Complex cmp_add(Complex a, Complex b) {
  Complex c;
  c.re = a.re + b.re;
  c.im = a.im + b.im;
  return c;
}

Complex cmp_mul(Complex a, Complex b) {
  Complex c;
  c.re = a.re * b.re - a.im * b.im;
  c.im = a.re * b.im + a.im * b.re;
  return c;
}

int main() {
  int x, y, iteration;
  Complex c, z;

  for (x = 0; x < DIM; x++) {
    for (y = 0; y < DIM; y++) {
      z.re = -2.0 + (x / (double)DIM) * 4.0;
      z.im = 1.0 + (y / (double)DIM) * 4.0;
      iteration = 0;
      do {
        c.re = z.re * z.re - z.im * z.im + 2.0;
        c.im = 2.0 * z.re * z.im;
        z = cmp_add(c, z);
        iteration++;
      } while (abs(z.re) < 2.0 && abs(z.im) < 2.0 && iteration < MAX_ITERATIONS);

      // Plot the number of iterations it took for the color of the pixel
      // (higher number of iterations = darker color)
      printf("%d ", iteration);
    }
    printf("\n");
  }

  return 0;
}