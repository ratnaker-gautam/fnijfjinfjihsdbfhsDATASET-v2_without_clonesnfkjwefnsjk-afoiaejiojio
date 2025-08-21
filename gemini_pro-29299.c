//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <complex.h>

// Adjust these values to change the fractal's appearance.
#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITERATIONS 256

// Function to calculate the number of iterations required to escape the
// Mandelbrot set for a given complex number.
int mandelbrot(double complex z) {
  int iterations = 0;
  double complex c = z;

  while (cabs(z) < 2 && iterations < MAX_ITERATIONS) {
    z = z * z + c;
    iterations++;
  }

  return iterations;
}

// Function to generate a fractal image using the Mandelbrot set.
void generate_fractal(int width, int height, char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  fprintf(fp, "P5\n%d %d\n255\n", width, height);

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      double complex z = -2.0 + (4.0 * x / width) + (4.0 * y / height) * I;
      int iterations = mandelbrot(z);

      // Map the number of iterations to a color.
      int color = (iterations * 255) / MAX_ITERATIONS;

      fputc(color, fp);
    }
  }

  fclose(fp);
}

int main() {
  generate_fractal(WIDTH, HEIGHT, "fractal.ppm");
  return 0;
}