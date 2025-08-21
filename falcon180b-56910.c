//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
  int image[WIDTH][HEIGHT];
  int flippedImage[WIDTH][HEIGHT];
  int brightness = 0;
  int contrast = 0;

  // Initialize the image with random values
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      image[i][j] = rand() % 256;
    }
  }

  // Flip the image
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      flippedImage[i][j] = image[WIDTH - i - 1][j];
    }
  }

  // Adjust brightness and contrast
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int value = flippedImage[i][j] + brightness;
      value = (int)round(value * (1 + contrast / 100.0));
      if (value < 0) {
        value = 0;
      } else if (value > 255) {
        value = 255;
      }
      flippedImage[i][j] = value;
    }
  }

  // Print the original and modified images
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", image[i][j]);
    }
    printf("\n");
  }

  printf("\n");

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%d ", flippedImage[i][j]);
    }
    printf("\n");
  }

  return 0;
}