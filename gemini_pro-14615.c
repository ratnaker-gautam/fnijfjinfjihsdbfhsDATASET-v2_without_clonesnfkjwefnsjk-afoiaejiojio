//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 256

int main() {
  // Create a complex plane
  double complex plane[WIDTH][HEIGHT];

  // Initialize the complex plane
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      plane[i][j] = ((double)i / WIDTH - 0.5) + ((double)j / HEIGHT - 0.5) * I;
    }
  }

  // Generate the fractal
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      double complex z = plane[i][j];
      int count = 0;
      while (cabs(z) < 2 && count < MAX_ITER) {
        z = z * z + plane[i][j];
        count++;
      }
      if (count == MAX_ITER) {
        plane[i][j] = 0;
      } else {
        plane[i][j] = count * 255 / MAX_ITER;
      }
    }
  }

  // Save the fractal to a file
  FILE *fp = fopen("fractal.ppm", "wb");
  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int r = creal(plane[i][j]);
      int g = cimag(plane[i][j]);
      int b = cabs(plane[i][j]);
      fprintf(fp, "%d %d %d ", r, g, b);
    }
  }
  fclose(fp);

  return 0;
}