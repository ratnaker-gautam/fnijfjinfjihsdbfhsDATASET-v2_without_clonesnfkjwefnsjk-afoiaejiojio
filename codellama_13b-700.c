//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
// Fractal Generation in Cryptic Style
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define MAX_ITER 100
#define PI 3.14159265359

typedef struct {
  float x;
  float y;
} complex;

complex c_mul(complex a, complex b) {
  return (complex) {a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x};
}

complex c_add(complex a, complex b) {
  return (complex) {a.x + b.x, a.y + b.y};
}

complex c_sub(complex a, complex b) {
  return (complex) {a.x - b.x, a.y - b.y};
}

complex c_div(complex a, complex b) {
  float div = b.x * b.x + b.y * b.y;
  return (complex) {(a.x * b.x + a.y * b.y) / div, (a.y * b.x - a.x * b.y) / div};
}

int mandelbrot(complex c, int max_iter) {
  complex z = (complex) {0.0, 0.0};
  for (int i = 0; i < max_iter; i++) {
    z = c_mul(z, z);
    z = c_add(z, c);
    if (z.x * z.x + z.y * z.y > 4.0) {
      return i;
    }
  }
  return max_iter;
}

int main() {
  srand(time(NULL));
  int max_iter = MAX_ITER;
  complex c = (complex) {(float)rand() / RAND_MAX * 3.5 - 2.0, (float)rand() / RAND_MAX * 2.0 - 1.0};
  int iter = mandelbrot(c, max_iter);
  printf("Mandelbrot set value at (%f, %f) is %d\n", c.x, c.y, iter);
  return 0;
}