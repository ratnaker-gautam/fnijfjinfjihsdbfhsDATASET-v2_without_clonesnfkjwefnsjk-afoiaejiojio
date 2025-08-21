//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: cheerful
// Generate a unique C Fractal Generation example program in a cheerful style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ITER 100
#define WIDTH 800
#define HEIGHT 600

typedef struct {
  double real;
  double imag;
} complex;

complex mandelbrot(complex c, int max_iter) {
  complex z = {0, 0};
  int iter = 0;
  while (iter < max_iter && (z.real * z.real + z.imag * z.imag) < 4) {
    double temp = z.real * z.real - z.imag * z.imag + c.real;
    z.imag = 2 * z.real * z.imag + c.imag;
    z.real = temp;
    iter++;
  }
  return z;
}

void draw_mandelbrot(complex c, int max_iter, char *buffer) {
  int x, y, iter;
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      complex z = mandelbrot(c, max_iter);
      if (z.real * z.real + z.imag * z.imag < 4) {
        buffer[y * WIDTH + x] = ' ';
      } else {
        buffer[y * WIDTH + x] = '*';
      }
    }
  }
}

int main() {
  char buffer[WIDTH * HEIGHT];
  complex c = {0, 0};
  int max_iter = MAX_ITER;
  draw_mandelbrot(c, max_iter, buffer);
  printf("Mandelbrot Set: \n");
  for (int i = 0; i < HEIGHT; i++) {
    printf("%s\n", buffer + i * WIDTH);
  }
  return 0;
}