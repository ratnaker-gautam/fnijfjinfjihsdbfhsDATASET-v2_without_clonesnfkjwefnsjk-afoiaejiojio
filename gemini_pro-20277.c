//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Function to generate a Mandelbrot set image
void mandelbrot(double center_x, double center_y, double zoom, int width, int height, int max_iter) {
  // Allocate memory for the image
  unsigned char* image = malloc(width * height * 3);

  // Iterate over each pixel in the image
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Convert pixel coordinates to complex number
      double c_real = center_x + (x - width / 2) / zoom;
      double c_imag = center_y + (y - height / 2) / zoom;
      double complex c = c_real + c_imag * I;

      // Initialize the complex variable z
      double complex z = 0;

      // Iterate the complex map
      int iter = 0;
      while (cabs(z) < 2 && iter < max_iter) {
        z = z * z + c;
        iter++;
      }

      // Set the pixel color based on the number of iterations
      int color = iter * 255 / max_iter;
      image[(y * width + x) * 3] = color;
      image[(y * width + x) * 3 + 1] = color;
      image[(y * width + x) * 3 + 2] = color;
    }
  }

  // Write the image to a file
  FILE* file = fopen("mandelbrot.ppm", "wb");
  fprintf(file, "P3\n%d %d\n255\n", width, height);
  fwrite(image, width * height * 3, 1, file);
  fclose(file);

  // Free the memory allocated for the image
  free(image);
}

int main() {
  // Generate a Mandelbrot set image with the following parameters:
  // center_x = -0.5
  // center_y = 0
  // zoom = 2
  // width = 1000
  // height = 1000
  // max_iter = 1000
  mandelbrot(-0.5, 0, 2, 1000, 1000, 1000);

  return 0;
}