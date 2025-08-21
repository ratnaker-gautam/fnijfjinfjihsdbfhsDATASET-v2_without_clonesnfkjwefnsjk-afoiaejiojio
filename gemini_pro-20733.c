//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a 2D array to store the pixel data
  int pixels[WIDTH][HEIGHT];

  // Generate random pixel values
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      pixels[i][j] = rand() % 256;
    }
  }

  // Create a histogram of the pixel values
  int histogram[256];
  for (int i = 0; i < 256; i++) {
    histogram[i] = 0;
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      histogram[pixels[i][j]]++;
    }
  }

  // Find the maximum value in the histogram
  int max_value = 0;
  for (int i = 0; i < 256; i++) {
    if (histogram[i] > max_value) {
      max_value = histogram[i];
    }
  }

  // Normalize the histogram
  for (int i = 0; i < 256; i++) {
    histogram[i] = (double)histogram[i] / max_value * 100;
  }

  // Print the histogram
  for (int i = 0; i < 256; i++) {
    printf("%d: %f\n", i, histogram[i]);
  }

  return 0;
}