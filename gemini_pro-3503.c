//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// Define the maximum size of the image
#define MAX_SIZE 1024

// Define the maximum size of the watermark
#define MAX_WATERMARK_SIZE 128

// Define the number of bits to use for the watermark
#define NUM_BITS 8

// Define the offset for the watermark
#define OFFSET 1

// Embed the watermark into the image
void embed_watermark(uint8_t *image, uint8_t *watermark, int size) {
  // Loop through each pixel in the image
  for (int i = 0; i < size; i++) {
    // Get the least significant bit of the pixel
    uint8_t lsb = image[i] & 1;

    // Get the bit from the watermark
    uint8_t bit = watermark[i / NUM_BITS] >> (i % NUM_BITS);

    // Set the least significant bit of the pixel to the bit from the watermark
    image[i] = (image[i] & ~1) | bit;
  }
}

// Extract the watermark from the image
void extract_watermark(uint8_t *image, uint8_t *watermark, int size) {
  // Loop through each pixel in the image
  for (int i = 0; i < size; i++) {
    // Get the least significant bit of the pixel
    uint8_t lsb = image[i] & 1;

    // Set the bit in the watermark
    watermark[i / NUM_BITS] |= lsb << (i % NUM_BITS);
  }
}

// Print the image
void print_image(uint8_t *image, int size) {
  // Loop through each pixel in the image
  for (int i = 0; i < size; i++) {
    // Print the pixel
    printf("%d ", image[i]);
  }

  // Print a newline
  printf("\n");
}

// Print the watermark
void print_watermark(uint8_t *watermark, int size) {
  // Loop through each bit in the watermark
  for (int i = 0; i < size; i++) {
    // Print the bit
    printf("%d", watermark[i]);
  }

  // Print a newline
  printf("\n");
}

// Main function
int main() {
  // Create the image
  uint8_t image[MAX_SIZE];

  // Create the watermark
  uint8_t watermark[MAX_WATERMARK_SIZE];

  // Initialize the image and watermark
  memset(image, 0, MAX_SIZE);
  memset(watermark, 0, MAX_WATERMARK_SIZE);

  // Read the image from a file
  FILE *fp = fopen("image.bmp", "rb");
  fread(image, 1, MAX_SIZE, fp);
  fclose(fp);

  // Read the watermark from a file
  fp = fopen("watermark.bmp", "rb");
  fread(watermark, 1, MAX_WATERMARK_SIZE, fp);
  fclose(fp);

  // Embed the watermark into the image
  embed_watermark(image, watermark, MAX_SIZE);

  // Print the original image
  printf("Original image:\n");
  print_image(image, MAX_SIZE);

  // Print the watermarked image
  printf("Watermarked image:\n");
  print_image(image, MAX_SIZE);

  // Extract the watermark from the image
  extract_watermark(image, watermark, MAX_SIZE);

  // Print the extracted watermark
  printf("Extracted watermark:\n");
  print_watermark(watermark, MAX_WATERMARK_SIZE);

  return 0;
}