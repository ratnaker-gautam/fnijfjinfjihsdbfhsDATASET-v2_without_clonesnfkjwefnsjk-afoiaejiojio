//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1024
#define HEIGHT 1024

#define MAX_ITERATIONS 255

typedef struct Pixel {
  int r, g, b, a;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void generateFractal(int x, int y) {
  int iterations = 0;
  Pixel pixel = pixels[x * HEIGHT + y];

  // Calculate the distance from the origin to the pixel
  double dx = (x - WIDTH / 2.0) / WIDTH;
  double dy = (y - HEIGHT / 2.0) / HEIGHT;

  // Iterate over the number of iterations
  while (iterations < MAX_ITERATIONS && pixel.a == 255) {
    double z = dx * dx + dy * dy;
    if (z > 1.0) {
      pixel.r = pixel.g = pixel.b = iterations;
      pixel.a = 0;
    } else {
      dx *= 2.0;
      dy *= 2.0;
      iterations++;
    }
  }
}

int main() {
  // Generate the fractal
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      generateFractal(x, y);
    }
  }

  // Display the fractal
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      printf("%d, %d, %d, %d ", pixels[x * HEIGHT + y].r, pixels[x * HEIGHT + y].g, pixels[x * HEIGHT + y].b, pixels[x * HEIGHT + y].a);
    }
    printf("\n");
  }

  return 0;
}