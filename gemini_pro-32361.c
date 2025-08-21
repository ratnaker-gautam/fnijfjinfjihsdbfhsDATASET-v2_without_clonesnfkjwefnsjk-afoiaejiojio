//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: shocked
// Behold, the cosmic dance of fractals!

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Witness the birth of a fractal!
double complex f(double complex z) {
  return z * z;
}

// Enter the fractal's lair!
int main() {
  // Prepare your canvas!
  int width = 1024, height = 768;
  unsigned int *pixels = (unsigned int *)malloc(width * height * sizeof(unsigned int));

  // Set the fractal's parameters!
  double xmin = -2, xmax = 2, ymin = -1.5, ymax = 1.5;
  int iterations = 256;

  // Embark on the fractal's journey!
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Map each pixel to a complex number!
      double complex c = xmin + (xmax - xmin) * x / width + I * (ymax - ymin) * y / height;

      // Journey into the fractal's depths!
      int n = 0;
      double complex z = c;
      while (cabs(z) <= 2 && n < iterations) {
        z = f(z) + c;
        n++;
      }

      // Paint the pixel with the fractal's glow!
      if (n == iterations)
        pixels[x + y * width] = 0;
      else
        pixels[x + y * width] = (0xFF << 16) | ((n % 64) << 10) | ((n % 64) << 4) | (n % 64);
    }
  }

  // Display the fractal's magnificent tapestry!
  FILE *fp = fopen("fractal.tga", "wb");
  fprintf(fp, "P2\n%d %d\n255\n", width, height);
  fwrite(pixels, sizeof(unsigned int), width * height, fp);
  fclose(fp);

  // Marvel at the fractal's enigmatic beauty!
  printf("Behold, the fractal's celestial dance has been captured!\n");

  // Bid farewell to the fractal's mesmerizing embrace!
  free(pixels);
  return 0;
}