//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH  640
#define HEIGHT 480

unsigned char image[WIDTH * HEIGHT];

int main() {
  FILE *fp = fopen("image.raw", "rb");
  if (fp == NULL) {
    printf("Error opening image file\n");
    return 1;
  }

  fread(image, 1, WIDTH * HEIGHT, fp);
  fclose(fp);

  // Flip the image horizontally
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH / 2; x++) {
      unsigned char temp = image[y * WIDTH + x];
      image[y * WIDTH + x] = image[y * WIDTH + WIDTH - x - 1];
      image[y * WIDTH + WIDTH - x - 1] = temp;
    }
  }

  // Increase the brightness by 50%
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    image[i] = (unsigned char) (image[i] * 1.5);
  }

  // Decrease the contrast by 50%
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    image[i] = (unsigned char) (127 + (image[i] - 127) * 0.5);
  }

  // Save the modified image to a file
  fp = fopen("modified_image.raw", "wb");
  if (fp == NULL) {
    printf("Error opening output image file\n");
    return 1;
  }

  fwrite(image, 1, WIDTH * HEIGHT, fp);
  fclose(fp);

  return 0;
}