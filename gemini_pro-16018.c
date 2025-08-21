//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

#define MAX_ITERATIONS 255

#define C_REAL -0.7
#define C_IMAG 0.27015

void set_pixel(int x, int y, int color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  int *pixels = (int *)malloc(WIDTH * HEIGHT * sizeof(int));
  pixels[y * WIDTH + x] = color;
  free(pixels);
}

int main() {
  FILE *fp = fopen("fractal.ppm", "wb");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file!\n");
    return EXIT_FAILURE;
  }

  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      double real = (double)x / (WIDTH - 1) * 3.5 - 2.5;
      double imag = (double)y / (HEIGHT - 1) * 2.0 - 1.0;

      double c_real = C_REAL;
      double c_imag = C_IMAG;

      int iterations = 0;
      while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4.0) {
        double real_temp = real * real - imag * imag + c_real;
        imag = 2.0 * real * imag + c_imag;
        real = real_temp;

        iterations++;
      }

      if (iterations == MAX_ITERATIONS) {
        set_pixel(x, y, 0);
      } else {
        int color = (255 - iterations) * 255 / MAX_ITERATIONS;
        set_pixel(x, y, (color << 16) | (color << 8) | color);
      }
    }
  }

  fclose(fp);

  return EXIT_SUCCESS;
}