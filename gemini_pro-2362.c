//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// The maximum number of iterations to perform.
#define MAX_ITERATIONS 1000

// The size of the image to generate.
#define IMAGE_SIZE 1000

// The center of the image.
#define CENTER_X 0.0
#define CENTER_Y 0.0

// The zoom level of the image.
#define ZOOM 1.0

// The color to use for each pixel.
#define COLOR_BLACK 0x000000
#define COLOR_WHITE 0xFFFFFF

// The function to generate the fractal.
void generate_fractal(int *image, int width, int height) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      // Convert the pixel coordinates to complex coordinates.
      double x = ((double)i / width - 0.5) * ZOOM + CENTER_X;
      double y = ((double)j / height - 0.5) * ZOOM + CENTER_Y;

      // Initialize the complex number.
      double c_x = x;
      double c_y = y;

      // Perform the iterations.
      int iteration = 0;
      while (iteration < MAX_ITERATIONS && (x * x + y * y) < 4.0) {
        // Calculate the next iteration.
        double xtemp = x * x - y * y + c_x;
        y = 2 * x * y + c_y;
        x = xtemp;

        // Increment the iteration count.
        iteration++;
      }

      // Set the pixel color.
      image[i + j * width] = iteration == MAX_ITERATIONS ? COLOR_BLACK : COLOR_WHITE;
    }
  }
}

// The main function.
int main() {
  // Allocate memory for the image.
  int *image = malloc(IMAGE_SIZE * IMAGE_SIZE * sizeof(int));

  // Generate the fractal.
  generate_fractal(image, IMAGE_SIZE, IMAGE_SIZE);

  // Write the image to a file.
  FILE *file = fopen("fractal.ppm", "wb");
  fprintf(file, "P3\n%d %d\n255\n", IMAGE_SIZE, IMAGE_SIZE);
  for (int i = 0; i < IMAGE_SIZE; i++) {
    for (int j = 0; j < IMAGE_SIZE; j++) {
      fprintf(file, "%d %d %d ", (image[i + j * IMAGE_SIZE] >> 16) & 0xFF, (image[i + j * IMAGE_SIZE] >> 8) & 0xFF, image[i + j * IMAGE_SIZE] & 0xFF);
    }
    fprintf(file, "\n");
  }
  fclose(file);

  // Free the memory for the image.
  free(image);

  return 0;
}