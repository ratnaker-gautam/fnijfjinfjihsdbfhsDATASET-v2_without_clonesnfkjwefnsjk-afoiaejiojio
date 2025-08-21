//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 1000
#define WIDTH 800
#define HEIGHT 600

typedef struct {
  float real;
  float imag;
} Complex;

void mandelbrot(int x, int y) {
  Complex z, c;
  int iter;
  double real, imag;

  real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
  imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
  c.real = real;
  c.imag = imag;

  z.real = 0.0;
  z.imag = 0.0;

  for (iter = 0; iter < MAX_ITER && (z.real * z.real + z.imag * z.imag) < 4.0; iter++) {
    double new_real = z.real * z.real - z.imag * z.imag + c.real;
    double new_imag = 2.0 * z.real * z.imag + c.imag;
    z.real = new_real;
    z.imag = new_imag;
  }

  if (iter == MAX_ITER) {
    printf(".");
  } else {
    printf("#");
  }
}

int main() {
  int x, y;

  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      mandelbrot(x, y);
    }
    printf("\n");
  }

  return 0;
}