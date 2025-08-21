//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: mind-bending
// A cosmic tapestry of fractals, where dimensions dance and colors ignite

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITERATIONS 256

// Embark on a cosmic journey through the Mandelbrot set
void mandelbrot(double complex c, int depth, int* buffer) {
  if (depth == MAX_ITERATIONS || cabs(c) > 2) {
    buffer[depth] = depth;
    return;
  }

  c = c * c + c;
  mandelbrot(c, depth + 1, buffer);
}

// Translate the depths of the fractal into a kaleidoscope of colors
void colorize(int* buffer, int width, int height, int* image) {
  for (int x = 0; x < width; x++) {
    for (int y = 0; y < height; y++) {
      int depth = buffer[y * width + x];
      int color = (depth % 256) | ((depth / 256) << 8);
      image[y * width + x] = color;
    }
  }
}

int main() {
  // Create a canvas for our cosmic masterpiece
  int* buffer = malloc(WIDTH * HEIGHT * sizeof(int));
  int* image = malloc(WIDTH * HEIGHT * sizeof(int));

  // Dive into the infinity of the complex plane
  for (double y = -2.0; y < 2.0; y += 4.0 / HEIGHT) {
    for (double x = -2.0; x < 2.0; x += 4.0 / WIDTH) {
      mandelbrot(x + I * y, 0, buffer);
    }
  }

  // Paint the canvas with the colors of the cosmos
  colorize(buffer, WIDTH, HEIGHT, image);

  // Save the fractal to a file for eternal admiration
  FILE* file = fopen("fractal.ppm", "wb");
  fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    fprintf(file, "%d %d %d\n", (image[i] >> 16) & 0xFF, (image[i] >> 8) & 0xFF, image[i] & 0xFF);
  }
  fclose(file);

  free(buffer);
  free(image);
  return 0;
}