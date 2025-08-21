//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
  // Initialize the fractal array
  double fractal[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      fractal[i][j] = 0;
    }
  }

  // Generate the fractal
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      double x = (i - WIDTH / 2) / (0.5 * WIDTH);
      double y = (j - HEIGHT / 2) / (0.5 * HEIGHT);
      double zx = x, zy = y;
      int iterations = 0;

      while (zx * zx + zy * zy < 4 && iterations < 255) {
        double temp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = temp;
        iterations++;
      }

      fractal[i][j] = iterations / 255.0;
    }
  }

  // Write the fractal to a file
  FILE *file = fopen("fractal.ppm", "wb");
  fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int r = (int)(fractal[i][j] * 255);
      int g = (int)(fractal[i][j] * 255);
      int b = (int)(fractal[i][j] * 255);
      fprintf(file, "%d %d %d ", r, g, b);
    }
  }
  fclose(file);

  return 0;
}