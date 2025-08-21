//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define MAX_ITER 1000

int main() {
  // Set up the image dimensions and initialize the output buffer
  int width = 800, height = 600;
  unsigned char *image = malloc(width * height * 3);

  // Iterate over each pixel in the image
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Convert the pixel coordinates to a complex number in the Mandelbrot set
      double cx = (x - width / 2) * 4.0 / width;
      double cy = (y - height / 2) * 4.0 / height;
      double complex c = cx + cy * I;

      // Iterate the complex number through the Mandelbrot set
      double complex z = 0;
      int iter = 0;
      while (cabs(z) < 2 && iter < MAX_ITER) {
        z = z * z + c;
        iter++;
      }

      // Color the pixel based on the number of iterations it took to escape the set
      if (iter == MAX_ITER) {
        // The pixel is in the set, so color it black
        image[y * width * 3 + x * 3] = 0;
        image[y * width * 3 + x * 3 + 1] = 0;
        image[y * width * 3 + x * 3 + 2] = 0;
      } else {
        // The pixel escaped the set, so color it with a gradient based on the number of iterations
        int color = 255 * iter / MAX_ITER;
        image[y * width * 3 + x * 3] = color;
        image[y * width * 3 + x * 3 + 1] = color;
        image[y * width * 3 + x * 3 + 2] = color;
      }
    }
  }

  // Write the image to a file
  FILE *file = fopen("mandelbrot.ppm", "wb");
  fprintf(file, "P3\n%d %d\n255\n", width, height);
  fwrite(image, 1, width * height * 3, file);
  fclose(file);

  // Free the image buffer
  free(image);

  return 0;
}