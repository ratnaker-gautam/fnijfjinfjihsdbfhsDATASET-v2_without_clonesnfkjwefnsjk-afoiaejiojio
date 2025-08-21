//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 256

typedef struct {
  double real;
  double imag;
} complex_number;

static complex_number
complex_add(complex_number a, complex_number b) {
  complex_number result;
  result.real = a.real + b.real;
  result.imag = a.imag + b.imag;
  return result;
}

static complex_number
complex_multiply(complex_number a, complex_number b) {
  complex_number result;
  result.real = a.real * b.real - a.imag * b.imag;
  result.imag = a.real * b.imag + a.imag * b.real;
  return result;
}

static int
mandelbrot_iteration(complex_number c) {
  complex_number z;
  z.real = c.real;
  z.imag = c.imag;
  int i;
  for (i = 0; i < MAX_ITERATIONS; i++) {
    z = complex_add(complex_multiply(z, z), c);
    if (z.real * z.real + z.imag * z.imag > 4) {
      return i;
    }
  }
  return MAX_ITERATIONS;
}

int main() {
  FILE *fp = fopen("mandelbrot.ppm", "w");
  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  int x, y;
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      double a = (x - WIDTH / 2) * 4.0 / WIDTH;
      double b = (y - HEIGHT / 2) * 4.0 / HEIGHT;
      complex_number c;
      c.real = a;
      c.imag = b;
      int iterations = mandelbrot_iteration(c);
      int color = iterations * 255 / MAX_ITERATIONS;
      fprintf(fp, "%d %d %d ", color, color, color);
    }
    fprintf(fp, "\n");
  }
  fclose(fp);
  return 0;
}