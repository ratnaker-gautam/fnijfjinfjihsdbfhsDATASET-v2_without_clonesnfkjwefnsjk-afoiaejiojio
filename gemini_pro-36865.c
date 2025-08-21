//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512

// Embed a watermark into an image
void embed_watermark(unsigned char *image, unsigned char *watermark, int watermark_width, int watermark_height) {
  // Check if the watermark is too large for the image
  if (watermark_width > IMAGE_WIDTH || watermark_height > IMAGE_HEIGHT) {
    fprintf(stderr, "Error: Watermark is too large for the image.\n");
    exit(1);
  }

  // Embed the watermark into the image
  for (int i = 0; i < watermark_height; i++) {
    for (int j = 0; j < watermark_width; j++) {
      // Get the pixel value at the current position
      unsigned char pixel_value = image[i * IMAGE_WIDTH + j];

      // Modify the pixel value to embed the watermark bit
      if (watermark[i * watermark_width + j]) {
        pixel_value |= 1;
      } else {
        pixel_value &= ~1;
      }

      // Set the pixel value back to the image
      image[i * IMAGE_WIDTH + j] = pixel_value;
    }
  }
}

// Extract a watermark from an image
void extract_watermark(unsigned char *image, unsigned char *watermark, int watermark_width, int watermark_height) {
  // Check if the watermark is too large for the image
  if (watermark_width > IMAGE_WIDTH || watermark_height > IMAGE_HEIGHT) {
    fprintf(stderr, "Error: Watermark is too large for the image.\n");
    exit(1);
  }

  // Extract the watermark from the image
  for (int i = 0; i < watermark_height; i++) {
    for (int j = 0; j < watermark_width; j++) {
      // Get the pixel value at the current position
      unsigned char pixel_value = image[i * IMAGE_WIDTH + j];

      // Extract the watermark bit from the pixel value
      watermark[i * watermark_width + j] = (pixel_value & 1) ? 1 : 0;
    }
  }
}

// Print an image to the console
void print_image(unsigned char *image) {
  for (int i = 0; i < IMAGE_HEIGHT; i++) {
    for (int j = 0; j < IMAGE_WIDTH; j++) {
      printf("%d ", image[i * IMAGE_WIDTH + j]);
    }
    printf("\n");
  }
}

// Print a watermark to the console
void print_watermark(unsigned char *watermark, int width, int height) {
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printf("%d ", watermark[i * width + j]);
    }
    printf("\n");
  }
}

int main() {
  // Create an image
  unsigned char image[IMAGE_HEIGHT * IMAGE_WIDTH];

  // Create a watermark
  unsigned char watermark[16 * 16];

  // Embed the watermark into the image
  embed_watermark(image, watermark, 16, 16);

  // Print the watermarked image to the console
  print_image(image);

  // Extract the watermark from the image
  extract_watermark(image, watermark, 16, 16);

  // Print the extracted watermark to the console
  print_watermark(watermark, 16, 16);

  return 0;
}