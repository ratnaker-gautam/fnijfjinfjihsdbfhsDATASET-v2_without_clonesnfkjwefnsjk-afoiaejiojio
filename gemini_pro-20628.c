//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define ZOOM 1.0
#define CENTERX 0.0
#define CENTERY 0.0

// Initialize the fractal image
char image[WIDTH][HEIGHT];

// Generate the fractal
void generate_fractal() {
  int x, y;
  double complex c, z;
  int iter;

  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      // Convert the pixel coordinates to complex coordinates
      c = ZOOM * (x - WIDTH / 2) / (WIDTH / 2) + CENTERX + I * ZOOM * (y - HEIGHT / 2) / (HEIGHT / 2) + CENTERY;

      // Initialize the iteration count
      iter = 0;

      // Iterate the complex number
      do {
        z = cpow(z, 2) + c;
        iter++;
      } while (cabs(z) < 2 && iter < MAX_ITER);

      // Set the pixel color based on the iteration count
      if (iter == MAX_ITER) {
        image[x][y] = '#';
      } else {
        image[x][y] = ' ';
      }
    }
  }
}

// Print the fractal to the console
void print_fractal() {
  int x, y;

  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      printf("%c", image[x][y]);
    }
    printf("\n");
  }
}

int main() {
  // Generate the fractal
  generate_fractal();

  // Print the fractal to the console
  print_fractal();

  return 0;
}