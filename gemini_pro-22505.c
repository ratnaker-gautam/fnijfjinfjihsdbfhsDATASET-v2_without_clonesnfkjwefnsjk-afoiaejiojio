//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 255

// Function to calculate the Mandelbrot set
int mandelbrot(double x, double y) {
  int iterations = 0;
  double zx = x, zy = y;
  while (iterations < MAX_ITERATIONS && zx * zx + zy * zy < 4) {
    double tmp = zx * zx - zy * zy + x;
    zy = 2 * zx * zy + y;
    zx = tmp;
    iterations++;
  }
  return iterations;
}

// Function to generate the fractal image
void generate_fractal(int *pixels) {
  double scale_x = 3.5 / WIDTH;
  double scale_y = 2.5 / HEIGHT;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      double cx = x * scale_x - 2.5;
      double cy = y * scale_y - 1.25;
      int iterations = mandelbrot(cx, cy);
      pixels[y * WIDTH + x] = iterations * 255 / MAX_ITERATIONS;
    }
  }
}

// Function to write the fractal image to a PPM file
void write_fractal(int *pixels, char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }
  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(pixels, sizeof(int), WIDTH * HEIGHT, fp);
  fclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
  // Allocate memory for the fractal image
  int *pixels = malloc(WIDTH * HEIGHT * sizeof(int));
  if (pixels == NULL) {
    perror("Error allocating memory");
    exit(1);
  }

  // Generate the fractal image
  generate_fractal(pixels);

  // Write the fractal image to a PPM file
  write_fractal(pixels, "fractal.ppm");

  // Free the memory allocated for the fractal image
  free(pixels);

  return 0;
}