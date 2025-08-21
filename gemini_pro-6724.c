//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800

int main() {

  // Create a canvas
  int canvas[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      canvas[i][j] = 0;
    }
  }

  // Define the complex plane
  double min_real = -2.0;
  double max_real = 2.0;
  double min_imag = -2.0;
  double max_imag = 2.0;

  // Generate the fractal
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {

      // Convert pixel coordinates to complex coordinates
      double real = min_real + (max_real - min_real) * i / WIDTH;
      double imag = min_imag + (max_imag - min_imag) * j / HEIGHT;

      // Initialize the complex number
      double c_real = real;
      double c_imag = imag;

      // Iterate the complex number
      int iterations = 0;
      while (c_real * c_real + c_imag * c_imag < 4 && iterations < 100) {

        // Calculate the next iteration
        double temp_real = c_real * c_real - c_imag * c_imag + real;
        double temp_imag = 2 * c_real * c_imag + imag;
        c_real = temp_real;
        c_imag = temp_imag;

        // Increment the iteration count
        iterations++;
      }

      // Color the pixel
      if (iterations == 100) {

        // The pixel is not in the Mandelbrot set
        canvas[i][j] = 0;
      } else {

        // The pixel is in the Mandelbrot set
        canvas[i][j] = 255 * iterations / 100;
      }
    }
  }

  // Write the canvas to a file
  FILE *fp = fopen("mandelbrot.ppm", "w");
  fprintf(fp, "P3\n");
  fprintf(fp, "%d %d\n", WIDTH, HEIGHT);
  fprintf(fp, "255\n");
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      fprintf(fp, "%d %d %d\n", canvas[i][j], canvas[i][j], canvas[i][j]);
    }
  }
  fclose(fp);

  return 0;
}