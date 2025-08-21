//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMBEDDED_IMAGE_SIZE 128
#define WATERMARK_SIZE 64

unsigned char embedded_image[EMBEDDED_IMAGE_SIZE][EMBEDDED_IMAGE_SIZE];
unsigned char watermark[WATERMARK_SIZE][WATERMARK_SIZE];
unsigned char watermarked_image[EMBEDDED_IMAGE_SIZE][EMBEDDED_IMAGE_SIZE];

void embed_watermark(void) {
  int i, j, k, l;
  float alpha = 0.5;

  for (i = 0; i < EMBEDDED_IMAGE_SIZE; i++) {
    for (j = 0; j < EMBEDDED_IMAGE_SIZE; j++) {
      for (k = 0; k < WATERMARK_SIZE; k++) {
        for (l = 0; l < WATERMARK_SIZE; l++) {
          watermarked_image[i][j] += (1 - alpha) * embedded_image[i][j] + alpha * watermark[k][l];
        }
      }
    }
  }
}

void extract_watermark(void) {
  int i, j, k, l;
  float beta = 0.5;

  for (i = 0; i < WATERMARK_SIZE; i++) {
    for (j = 0; j < WATERMARK_SIZE; j++) {
      for (k = 0; k < EMBEDDED_IMAGE_SIZE; k++) {
        for (l = 0; l < EMBEDDED_IMAGE_SIZE; l++) {
          watermark[i][j] += (1 - beta) * watermarked_image[k][l] - beta * embedded_image[k][l];
        }
      }
    }
  }
}

int main(void) {
  // Load the embedded image from a file.
  FILE *embedded_image_file = fopen("embedded_image.bmp", "rb");
  fread(embedded_image, sizeof(unsigned char), EMBEDDED_IMAGE_SIZE * EMBEDDED_IMAGE_SIZE, embedded_image_file);
  fclose(embedded_image_file);

  // Load the watermark from a file.
  FILE *watermark_file = fopen("watermark.bmp", "rb");
  fread(watermark, sizeof(unsigned char), WATERMARK_SIZE * WATERMARK_SIZE, watermark_file);
  fclose(watermark_file);

  // Embed the watermark in the embedded image.
  embed_watermark();

  // Save the watermarked image to a file.
  FILE *watermarked_image_file = fopen("watermarked_image.bmp", "wb");
  fwrite(watermarked_image, sizeof(unsigned char), EMBEDDED_IMAGE_SIZE * EMBEDDED_IMAGE_SIZE, watermarked_image_file);
  fclose(watermarked_image_file);

  // Extract the watermark from the watermarked image.
  extract_watermark();

  // Save the extracted watermark to a file.
  FILE *extracted_watermark_file = fopen("extracted_watermark.bmp", "wb");
  fwrite(watermark, sizeof(unsigned char), WATERMARK_SIZE * WATERMARK_SIZE, extracted_watermark_file);
  fclose(extracted_watermark_file);

  return 0;
}