//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
  // Initialize the output image
  unsigned char *image = malloc(WIDTH * HEIGHT * 3);

  // Set the background color to black
  for (int i = 0; i < WIDTH * HEIGHT * 3; i++) {
    image[i] = 0;
  }

  // Define the fractal parameters
  double cx = 0.4;
  double cy = 0.6;
  double zoom = 1.0;
  int max_iterations = 100;

  // Iterate over each pixel in the output image
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      // Convert the pixel coordinates to complex coordinates
      double c = cx + (x - WIDTH / 2) / (zoom * WIDTH);
      double d = cy + (y - HEIGHT / 2) / (zoom * HEIGHT);

      // Initialize the complex number z
      double complex z = 0;

      // Iterate z through the Mandelbrot set equation
      int iterations = 0;
      while (cabs(z) <= 2.0 && iterations < max_iterations) {
        z = z * z + c;
        iterations++;
      }

      // Set the pixel color based on the number of iterations
      if (iterations == max_iterations) {
        image[(x + y * WIDTH) * 3 + 0] = 0;
        image[(x + y * WIDTH) * 3 + 1] = 0;
        image[(x + y * WIDTH) * 3 + 2] = 0;
      } else {
        image[(x + y * WIDTH) * 3 + 0] = (iterations * 255) / max_iterations;
        image[(x + y * WIDTH) * 3 + 1] = (iterations * 255) / max_iterations;
        image[(x + y * WIDTH) * 3 + 2] = (iterations * 255) / max_iterations;
      }
    }
  }

  // Write the output image to a file
  FILE *fp = fopen("fractal.ppm", "wb");
  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
  fclose(fp);

  // Free the memory allocated for the output image
  free(image);

  return 0;
}