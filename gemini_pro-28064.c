//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// The Mandelbrot set is a set of complex numbers whose orbits under the iteration
// z -> z^2 + c never leave the complex plane.
int main() {
  // Define the complex plane.
  const double xmin = -2.0;
  const double xmax = 1.0;
  const double ymin = -1.5;
  const double ymax = 1.5;

  // Define the maximum number of iterations.
  const int max_iterations = 100;

  // Create a 2D array of complex numbers.
  complex **plane = malloc(sizeof(complex *) * (ymax - ymin));
  for (int i = 0; i < ymax - ymin; i++) {
    plane[i] = malloc(sizeof(complex) * (xmax - xmin));
  }

  // Initialize the complex plane.
  for (int i = 0; i < ymax - ymin; i++) {
    for (int j = 0; j < xmax - xmin; j++) {
      plane[i][j] = (xmax - xmin) * j / (xmax - xmin) + (xmin + ymin) * i / (ymax - ymin);
    }
  }

  // Iterate over the complex plane.
  for (int i = 0; i < ymax - ymin; i++) {
    for (int j = 0; j < xmax - xmin; j++) {
      // Initialize the complex number.
      complex z = plane[i][j];

      // Iterate the complex number.
      for (int k = 0; k < max_iterations; k++) {
        z = z * z + plane[i][j];

        // If the complex number has left the complex plane, break out of the loop.
        if (cabs(z) > 2.0) {
          plane[i][j] = k;
          break;
        }
      }
    }
  }

  // Print the complex plane.
  for (int i = 0; i < ymax - ymin; i++) {
    for (int j = 0; j < xmax - xmin; j++) {
      printf("%d ", plane[i][j]);
    }
    printf("\n");
  }

  // Free the complex plane.
  for (int i = 0; i < ymax - ymin; i++) {
    free(plane[i]);
  }
  free(plane);

  return 0;
}