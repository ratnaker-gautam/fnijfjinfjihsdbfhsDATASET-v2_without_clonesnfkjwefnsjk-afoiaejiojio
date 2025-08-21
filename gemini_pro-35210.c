//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Initialize the complex plane
#define WIDTH 800
#define HEIGHT 600
complex double plane[WIDTH][HEIGHT];

// Initialize the color palette
#define NUM_COLORS 256
unsigned int palette[NUM_COLORS];

// Initialize the fractal parameters
#define MAX_ITERATIONS 256
#define C -0.7 + 0.27015i

// Generate the fractal
void generate_fractal() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      complex double z = 0;
      int iterations = 0;

      while (cabs(z) < 2 && iterations < MAX_ITERATIONS) {
        z = z * z + C;
        iterations++;
      }

      plane[x][y] = z;
    }
  }
}

// Color the fractal
void color_fractal() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      complex double z = plane[x][y];
      int iterations = 0;

      while (cabs(z) < 2 && iterations < MAX_ITERATIONS) {
        z = z * z + C;
        iterations++;
      }

      int color = iterations % NUM_COLORS;
      plane[x][y] = palette[color];
    }
  }
}

// Save the fractal to a file
void save_fractal(const char *filename) {
  FILE *file = fopen(filename, "w");

  fprintf(file, "P3\n");
  fprintf(file, "%d %d\n", WIDTH, HEIGHT);
  fprintf(file, "255\n");

  for (int y = HEIGHT - 1; y >= 0; y--) {
    for (int x = 0; x < WIDTH; x++) {
      unsigned int color = plane[x][y];
      fprintf(file, "%d %d %d ", (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
    }

    fprintf(file, "\n");
  }

  fclose(file);
}

// Main function
int main(int argc, char **argv) {
  // Initialize the color palette
  for (int i = 0; i < NUM_COLORS; i++) {
    palette[i] = 0;
  }

  palette[0] = 0x000000;
  palette[1] = 0x0000FF;
  palette[2] = 0x00FF00;
  palette[3] = 0x00FFFF;
  palette[4] = 0xFF0000;
  palette[5] = 0xFF00FF;
  palette[6] = 0xFFFF00;
  palette[7] = 0xFFFFFF;

  // Generate the fractal
  generate_fractal();

  // Color the fractal
  color_fractal();

  // Save the fractal to a file
  save_fractal("fractal.ppm");

  return 0;
}