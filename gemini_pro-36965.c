//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Alan Turing
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_ITERATIONS 1000

typedef struct Complex {
  double real;
  double imaginary;
} Complex;

Complex c_add(Complex a, Complex b) {
  Complex c;
  c.real = a.real + b.real;
  c.imaginary = a.imaginary + b.imaginary;
  return c;
}

Complex c_multiply(Complex a, Complex b) {
  Complex c;
  c.real = a.real * b.real - a.imaginary * b.imaginary;
  c.imaginary = a.real * b.imaginary + a.imaginary * b.real;
  return c;
}

int mandelbrot(Complex c) {
  Complex z = {0, 0};
  int iterations = 0;
  while (iterations < MAX_ITERATIONS && z.real * z.real + z.imaginary * z.imaginary < 4) {
    z = c_add(c_multiply(z, z), c);
    iterations++;
  }
  return iterations;
}

int main() {
  FILE *fp = fopen("mandelbrot.ppm", "wb");
  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      double cx = (x - WIDTH / 2) * 4.0 / WIDTH;
      double cy = (y - HEIGHT / 2) * 4.0 / HEIGHT;
      Complex c = {cx, cy};
      int iterations = mandelbrot(c);
      uint8_t color = 255 * (iterations == MAX_ITERATIONS ? 0 : iterations / (double)MAX_ITERATIONS);
      fprintf(fp, "%d %d %d ", color, color, color);
    }
  }

  fclose(fp);

  return 0;
}