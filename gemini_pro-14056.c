//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: curious
// Let us paint and see the beauty that fractals bring to our eyes

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Introducing fractal's playground
#define WIDTH 800
#define HEIGHT 600

// Our very own pixel painter
void paintPixel(int x, int y, int r, int g, int b) {
  // Oops! This is just a placeholder. Implement me!
}

// The heart of the fractal - the Mandelbrot set
void mandelbrot(int maxIterations) {
  // Iterate over each pixel
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      // Calculate the complex coordinate for this pixel
      double cx = (x - WIDTH / 2.0) * 4.0 / WIDTH;
      double cy = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
      
      // Initialize the complex number (z) for this pixel
      double zx = 0.0, zy = 0.0;
      
      // Iterate to check if the point is in the Mandelbrot set
      int iteration = 0;
      while (zx * zx + zy * zy < 4 && iteration < maxIterations) {
        // z = z^2 + c
        double temp = zx * zx - zy * zy + cx;
        zy = 2.0 * zx * zy + cy;
        zx = temp;
        iteration++;
      }
      
      // Color the pixel based on the number of iterations
      if (iteration == maxIterations) {
        paintPixel(x, y, 0, 0, 0); // Black for points outside the set
      } else {
        int color = (iteration * 255) / maxIterations;
        paintPixel(x, y, color, color, color); // Shade of gray for points inside the set
      }
    }
  }
}

int main() {
  // Let's create a blank canvas
  int maxIterations = 1000;
  mandelbrot(maxIterations);
  
  // Tada! Our fractal masterpiece is ready
  
  return 0;
}