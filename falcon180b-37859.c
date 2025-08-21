//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
  int image[WIDTH][HEIGHT] = {0};

  // Load image data from file
  FILE *fp = fopen("image.dat", "rb");
  if (fp == NULL) {
    printf("Error: Could not open image file.\n");
    exit(1);
  }

  fread(image, sizeof(int), WIDTH * HEIGHT, fp);
  fclose(fp);

  // Flip image horizontally
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      int newX = WIDTH - x - 1;
      int newY = y;
      image[newX][newY] = image[x][y];
    }
  }

  // Change brightness
  int brightness = 50;
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      int value = image[x][y] + brightness;
      if (value > 255) {
        value = 255;
      } else if (value < 0) {
        value = 0;
      }
      image[x][y] = value;
    }
  }

  // Change contrast
  int contrast = 30;
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      int value = image[x][y] + contrast;
      if (value > 255) {
        value = 255;
      } else if (value < 0) {
        value = 0;
      }
      image[x][y] = value;
    }
  }

  // Save modified image to file
  FILE *fp2 = fopen("modified_image.dat", "wb");
  if (fp2 == NULL) {
    printf("Error: Could not open output file.\n");
    exit(1);
  }

  fwrite(image, sizeof(int), WIDTH * HEIGHT, fp2);
  fclose(fp2);

  printf("Image processing completed successfully.\n");

  return 0;
}