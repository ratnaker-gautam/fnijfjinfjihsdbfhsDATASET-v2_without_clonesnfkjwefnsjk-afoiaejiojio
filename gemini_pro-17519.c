//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
  // Create a bitmap file
  FILE *fp = fopen("fractal.bmp", "wb");
  fprintf(fp, "BM%c%c%c%c%c\x00%c\x00%c\x00%c%c%c%c%c%c%c%c\x00%c%c%c%c%c%c%c%c%c%c%c%c",
          0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, WIDTH, 0, HEIGHT, 0, 1, 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

  // Allocate memory for the image data
  unsigned char *data = malloc(WIDTH * HEIGHT * 3);

  // Iterate over each pixel in the image
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Calculate the complex number for the pixel
      double cx = (x - WIDTH / 2) * 4.0 / WIDTH;
      double cy = (y - HEIGHT / 2) * 4.0 / HEIGHT;
      double complex c = cx + cy * I;

      // Iterate the complex number through the Mandelbrot set
      int iterations = 0;
      double complex z = 0;
      while (cabs(z) < 2 && iterations < 255) {
        z = z * z + c;
        iterations++;
      }

      // Set the pixel color based on the number of iterations
      int color = 255 - iterations;
      data[y * WIDTH * 3 + x * 3 + 0] = color;
      data[y * WIDTH * 3 + x * 3 + 1] = color;
      data[y * WIDTH * 3 + x * 3 + 2] = color;
    }
  }

  // Write the image data to the file
  fwrite(data, 1, WIDTH * HEIGHT * 3, fp);

  // Free the allocated memory
  free(data);

  // Close the file
  fclose(fp);

  return 0;
}