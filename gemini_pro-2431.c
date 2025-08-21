//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define NUM_PIXELS 1000000

typedef struct {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
} pixel_t;

// Embed a watermark into an array of pixels.
// The watermark is a binary string.
void embed_watermark(pixel_t *pixels, uint32_t num_pixels, const char *watermark) {
  int watermark_index = 0;
  for (uint32_t i = 0; i < num_pixels; i++) {
    // Get the least significant bit of each color channel.
    uint8_t red_lsb = pixels[i].red & 1;
    uint8_t green_lsb = pixels[i].green & 1;
    uint8_t blue_lsb = pixels[i].blue & 1;

    // Set the least significant bit of each color channel to the next bit of the watermark.
    if (watermark[watermark_index] == '0') {
      pixels[i].red &= ~1;
      pixels[i].green &= ~1;
      pixels[i].blue &= ~1;
    } else {
      pixels[i].red |= 1;
      pixels[i].green |= 1;
      pixels[i].blue |= 1;
    }

    // Increment the watermark index.
    watermark_index++;

    // If we have reached the end of the watermark, loop back to the beginning.
    if (watermark_index == strlen(watermark)) {
      watermark_index = 0;
    }
  }
}

// Extract a watermark from an array of pixels.
char *extract_watermark(pixel_t *pixels, uint32_t num_pixels) {
  int watermark_index = 0;
  char *watermark = malloc(num_pixels + 1);
  if (watermark == NULL) {
    return NULL;
  }

  for (uint32_t i = 0; i < num_pixels; i++) {
    // Get the least significant bit of each color channel.
    uint8_t red_lsb = pixels[i].red & 1;
    uint8_t green_lsb = pixels[i].green & 1;
    uint8_t blue_lsb = pixels[i].blue & 1;

    // Set the corresponding bit in the watermark.
    if (red_lsb == 0 && green_lsb == 0 && blue_lsb == 0) {
      watermark[watermark_index] = '0';
    } else {
      watermark[watermark_index] = '1';
    }

    // Increment the watermark index.
    watermark_index++;
  }

  // Null-terminate the watermark.
  watermark[watermark_index] = '\0';

  return watermark;
}

int main() {
  // Create an array of pixels.
  pixel_t *pixels = malloc(NUM_PIXELS * sizeof(pixel_t));
  if (pixels == NULL) {
    return 1;
  }

  // Initialize the pixels with random values.
  for (uint32_t i = 0; i < NUM_PIXELS; i++) {
    pixels[i].red = rand() % 256;
    pixels[i].green = rand() % 256;
    pixels[i].blue = rand() % 256;
  }

  // Embed a watermark into the pixels.
  const char *watermark = "This is a secret message.";
  embed_watermark(pixels, NUM_PIXELS, watermark);

  // Save the watermarked image to a file.
  FILE *file = fopen("watermarked_image.bmp", "wb");
  if (file == NULL) {
    return 1;
  }

  fwrite(pixels, sizeof(pixel_t), NUM_PIXELS, file);
  fclose(file);

  // Extract the watermark from the saved image.
  file = fopen("watermarked_image.bmp", "rb");
  if (file == NULL) {
    return 1;
  }

  fread(pixels, sizeof(pixel_t), NUM_PIXELS, file);
  fclose(file);

  char *extracted_watermark = extract_watermark(pixels, NUM_PIXELS);
  if (extracted_watermark == NULL) {
    return 1;
  }

  // Print the extracted watermark.
  printf("Extracted watermark: %s\n", extracted_watermark);

  free(pixels);
  free(extracted_watermark);

  return 0;
}