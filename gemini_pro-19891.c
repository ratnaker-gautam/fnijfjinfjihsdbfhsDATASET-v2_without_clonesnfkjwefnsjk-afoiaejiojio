//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512

// Function to embed a watermark into an image
void embedWatermark(unsigned char *image, unsigned char *watermark, int watermarkWidth, int watermarkHeight) {
  // Iterate over the image pixels
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    // Get the pixel value
    unsigned char pixel = image[i];

    // Get the watermark pixel value
    int watermarkX = i % watermarkWidth;
    int watermarkY = i / watermarkWidth;
    unsigned char watermarkPixel = watermark[watermarkX + watermarkY * watermarkWidth];

    // Embed the watermark pixel into the image pixel using the LSB
    image[i] = (pixel & 0xFE) | (watermarkPixel & 0x01);
  }
}

// Function to extract a watermark from an image
void extractWatermark(unsigned char *image, unsigned char *watermark, int watermarkWidth, int watermarkHeight) {
  // Iterate over the image pixels
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    // Get the pixel value
    unsigned char pixel = image[i];

    // Extract the watermark pixel value from the LSB
    int watermarkX = i % watermarkWidth;
    int watermarkY = i / watermarkWidth;
    watermark[watermarkX + watermarkY * watermarkWidth] = pixel & 0x01;
  }
}

// Main function
int main() {
  // Load the image
  unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];
  FILE *imageFile = fopen("image.bmp", "rb");
  fread(image, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, imageFile);
  fclose(imageFile);

  // Load the watermark
  unsigned char watermark[64 * 64];
  FILE *watermarkFile = fopen("watermark.bmp", "rb");
  fread(watermark, sizeof(unsigned char), 64 * 64, watermarkFile);
  fclose(watermarkFile);

  // Embed the watermark into the image
  embedWatermark(image, watermark, 64, 64);

  // Save the watermarked image
  FILE *watermarkedImageFile = fopen("watermarked_image.bmp", "wb");
  fwrite(image, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, watermarkedImageFile);
  fclose(watermarkedImageFile);

  // Extract the watermark from the image
  unsigned char extractedWatermark[64 * 64];
  extractWatermark(image, extractedWatermark, 64, 64);

  // Save the extracted watermark
  FILE *extractedWatermarkFile = fopen("extracted_watermark.bmp", "wb");
  fwrite(extractedWatermark, sizeof(unsigned char), 64 * 64, extractedWatermarkFile);
  fclose(extractedWatermarkFile);

  return 0;
}