//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define WIDTH  640
#define HEIGHT 480

int main() {
  unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
  if (image == NULL) {
    fprintf(stderr, "Error allocating memory for image\n");
    return 1;
  }

  // Load the image from a file
  FILE *file = fopen("image.bmp", "rb");
  if (file == NULL) {
    fprintf(stderr, "Error opening image file\n");
    free(image);
    return 1;
  }
  fread(image, WIDTH * HEIGHT * 3, 1, file);
  fclose(file);

  // Flip the image horizontally
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH / 2; x++) {
      unsigned char tmp = image[y * WIDTH * 3 + x * 3];
      image[y * WIDTH * 3 + x * 3] = image[y * WIDTH * 3 + (WIDTH - x - 1) * 3];
      image[y * WIDTH * 3 + (WIDTH - x - 1) * 3] = tmp;
    }
  }

  // Change the brightness and contrast of the image
  float brightness = 1.2;
  float contrast = 1.5;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      for (int c = 0; c < 3; c++) {
        int value = image[y * WIDTH * 3 + x * 3 + c];
        value = (value - 128) * contrast + 128;
        value = value * brightness;
        if (value < 0) value = 0;
        if (value > 255) value = 255;
        image[y * WIDTH * 3 + x * 3 + c] = value;
      }
    }
  }

  // Save the image to a file
  file = fopen("new_image.bmp", "wb");
  if (file == NULL) {
    fprintf(stderr, "Error opening output image file\n");
    free(image);
    return 1;
  }
  fwrite(image, WIDTH * HEIGHT * 3, 1, file);
  fclose(file);

  free(image);

  return 0;
}