//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: happy
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Embeds a watermark into an image using the LSB (Least Significant Bit) method.
void embedWatermark(unsigned char *image, int imageSize, unsigned char *watermark, int watermarkSize) {
  // Check if the image is large enough to hold the watermark.
  if (imageSize < watermarkSize) {
    printf("Error: The image is not large enough to hold the watermark.\n");
    return;
  }

  // Embed the watermark into the image.
  for (int i = 0; i < watermarkSize; i++) {
    // Get the least significant bit of the watermark.
    int watermarkBit = watermark[i] & 1;

    // Get the least significant bit of the image.
    int imageBit = image[i] & 1;

    // If the watermark bit is 1 and the image bit is 0, set the image bit to 1.
    if (watermarkBit == 1 && imageBit == 0) {
      image[i] |= 1;
    }

    // If the watermark bit is 0 and the image bit is 1, set the image bit to 0.
    if (watermarkBit == 0 && imageBit == 1) {
      image[i] &= ~1;
    }
  }

  // Print a success message.
  printf("Watermark embedded successfully!\n");
}

// Extracts the watermark from an image using the LSB (Least Significant Bit) method.
void extractWatermark(unsigned char *image, int imageSize, unsigned char *watermark, int watermarkSize) {
  // Extract the watermark from the image.
  for (int i = 0; i < watermarkSize; i++) {
    // Get the least significant bit of the image.
    watermark[i] = image[i] & 1;
  }

  // Print the extracted watermark.
  printf("Extracted watermark: ");
  for (int i = 0; i < watermarkSize; i++) {
    printf("%d", watermark[i]);
  }
  printf("\n");
}

// Main function.
int main() {
  // Create an image.
  unsigned char image[] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
  int imageSize = sizeof(image) / sizeof(image[0]);

  // Create a watermark.
  unsigned char watermark[] = {1, 0, 1, 0, 1, 0, 1, 0};
  int watermarkSize = sizeof(watermark) / sizeof(watermark[0]);

  // Embed the watermark into the image.
  embedWatermark(image, imageSize, watermark, watermarkSize);

  // Extract the watermark from the image.
  extractWatermark(image, imageSize, watermark, watermarkSize);

  return 0;
}