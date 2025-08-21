//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef unsigned char pixel;

#define WIDTH 512
#define HEIGHT 512

int main() {
  // Open the image file
  FILE *fp = fopen("image.raw", "rb");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Read the image data into a buffer
  pixel *data = malloc(WIDTH * HEIGHT * sizeof(pixel));
  if (data == NULL) {
    perror("Error allocating memory");
    fclose(fp);
    return EXIT_FAILURE;
  }
  fread(data, sizeof(pixel), WIDTH * HEIGHT, fp);
  fclose(fp);

  // Flip the image horizontally
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH / 2; j++) {
      pixel temp = data[i * WIDTH + j];
      data[i * WIDTH + j] = data[i * WIDTH + WIDTH - j - 1];
      data[i * WIDTH + WIDTH - j - 1] = temp;
    }
  }

  // Change the brightness and contrast
  float brightness = 0.5;
  float contrast = 1.5;
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      float new_value = brightness + contrast * (data[i * WIDTH + j] - 128);
      data[i * WIDTH + j] = (unsigned char)fmin(fmax(new_value, 0), 255);
    }
  }

  // Write the modified image data to a new file
  fp = fopen("modified_image.raw", "wb");
  if (fp == NULL) {
    perror("Error opening file");
    free(data);
    return EXIT_FAILURE;
  }
  fwrite(data, sizeof(pixel), WIDTH * HEIGHT, fp);
  fclose(fp);

  // Free the allocated memory
  free(data);

  return EXIT_SUCCESS;
}