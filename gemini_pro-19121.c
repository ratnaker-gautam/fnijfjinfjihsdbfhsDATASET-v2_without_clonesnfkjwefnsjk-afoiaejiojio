//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
  unsigned char red;
  unsigned char green;
  unsigned char blue;
} pixel;

void flip_image(pixel *image, int width, int height) {
  for (int i = 0; i < height / 2; i++) {
    for (int j = 0; j < width; j++) {
      pixel temp = image[i * width + j];
      image[i * width + j] = image[(height - 1 - i) * width + j];
      image[(height - 1 - i) * width + j] = temp;
    }
  }
}

void change_brightness(pixel *image, int width, int height, float brightness) {
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      image[i * width + j].red = (unsigned char)fmin(255, image[i * width + j].red * brightness);
      image[i * width + j].green = (unsigned char)fmin(255, image[i * width + j].green * brightness);
      image[i * width + j].blue = (unsigned char)fmin(255, image[i * width + j].blue * brightness);
    }
  }
}

void change_contrast(pixel *image, int width, int height, float contrast) {
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      image[i * width + j].red = (unsigned char)fmin(255, 128 + contrast * (image[i * width + j].red - 128));
      image[i * width + j].green = (unsigned char)fmin(255, 128 + contrast * (image[i * width + j].green - 128));
      image[i * width + j].blue = (unsigned char)fmin(255, 128 + contrast * (image[i * width + j].blue - 128));
    }
  }
}

int main() {
  pixel image[WIDTH * HEIGHT];

  // Read the image from a file
  FILE *file = fopen("image.bmp", "rb");
  if (file == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  fread(image, sizeof(pixel), WIDTH * HEIGHT, file);
  fclose(file);

  // Flip the image
  flip_image(image, WIDTH, HEIGHT);

  // Change the brightness
  change_brightness(image, WIDTH, HEIGHT, 1.5);

  // Change the contrast
  change_contrast(image, WIDTH, HEIGHT, 1.5);

  // Write the image to a file
  file = fopen("image_processed.bmp", "wb");
  if (file == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  fwrite(image, sizeof(pixel), WIDTH * HEIGHT, file);
  fclose(file);

  return 0;
}