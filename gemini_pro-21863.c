//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char image[WIDTH][HEIGHT];
unsigned char watermark[WIDTH][HEIGHT];

int main() {
  // Read the image
  FILE *fp = fopen("image.bmp", "rb");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
  fclose(fp);

  // Read the watermark
  fp = fopen("watermark.bmp", "rb");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  fread(watermark, sizeof(unsigned char), WIDTH * HEIGHT, fp);
  fclose(fp);

  // Embed the watermark in the image
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      image[i][j] = (image[i][j] & 0xF8) | (watermark[i][j] & 0x07);
    }
  }

  // Write the watermarked image
  fp = fopen("watermarked_image.bmp", "wb");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
  fclose(fp);

  return EXIT_SUCCESS;
}