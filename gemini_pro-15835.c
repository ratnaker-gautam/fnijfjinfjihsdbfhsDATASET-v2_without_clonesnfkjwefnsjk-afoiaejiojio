//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 255

char* palette = " .,-~*\"!#%&@";

int main() {
  // Create a canvas
  unsigned char* canvas = malloc(WIDTH * HEIGHT);

  // Iterate over each pixel
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Calculate the complex coordinate for the pixel
      double cx = (x - WIDTH / 2) / (0.5 * WIDTH);
      double cy = (y - HEIGHT / 2) / (0.5 * HEIGHT);

      // Initialize the complex number
      double complex c = cx + cy * I;

      // Initialize the iteration count
      int iterations = 0;

      // Iterate until the complex number escapes or the maximum number of iterations is reached
      while (cabs(c) <= 2 && iterations < MAX_ITERATIONS) {
        // Apply the Mandelbrot iteration
        c = c * c + cx + cy * I;

        // Increment the iteration count
        iterations++;
      }

      // Set the pixel to the corresponding color from the palette
      canvas[y * WIDTH + x] = palette[iterations % strlen(palette)];
    }
  }

  // Write the canvas to a file
  FILE* file = fopen("mandelbrot.ppm", "wb");
  fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(canvas, WIDTH * HEIGHT, 1, file);
  fclose(file);

  // Free the canvas
  free(canvas);

  return 0;
}