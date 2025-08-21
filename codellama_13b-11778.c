//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 100
#define MAX_COLOR 255

typedef struct {
  double real;
  double imag;
} Complex;

void generate_mandelbrot(int width, int height, Complex z, Complex c, int max_iterations) {
  int iteration;
  double z_real, z_imag, z_abs;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      z_real = z.real;
      z_imag = z.imag;
      z_abs = sqrt(z_real * z_real + z_imag * z_imag);

      for (iteration = 0; iteration < max_iterations; iteration++) {
        if (z_abs > 2.0) {
          break;
        }

        z_real = z_real * z_real - z_imag * z_imag + c.real;
        z_imag = 2.0 * z_real * z_imag + c.imag;
        z_abs = sqrt(z_real * z_real + z_imag * z_imag);
      }

      if (iteration == max_iterations) {
        printf(".");
      } else {
        printf("%c", iteration % 2 == 0 ? '*' : ' ');
      }
    }
    printf("\n");
  }
}

int main() {
  Complex z, c;
  int width, height;

  z.real = -2.0;
  z.imag = -1.0;
  c.real = 0.0;
  c.imag = 0.0;
  width = 80;
  height = 40;

  generate_mandelbrot(width, height, z, c, MAX_ITERATIONS);

  return 0;
}