//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the image
#define MAX_SIZE 1024

// Define the maximum size of the watermark
#define MAX_WATERMARK_SIZE 128

// Define the threshold for the watermark
#define THRESHOLD 0.5

// Load the image from a file
unsigned char *load_image(char *filename, int *width, int *height) {
  // Open the file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    return NULL;
  }

  // Read the header
  unsigned char header[14];
  if (fread(header, 1, 14, fp) != 14) {
    perror("Error reading header");
    fclose(fp);
    return NULL;
  }

  // Check the header
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: not a BMP file\n");
    fclose(fp);
    return NULL;
  }

  // Read the width and height
  *width = header[18] + (header[19] << 8);
  *height = header[22] + (header[23] << 8);

  // Check the width and height
  if (*width > MAX_SIZE || *height > MAX_SIZE) {
    fprintf(stderr, "Error: image too large\n");
    fclose(fp);
    return NULL;
  }

  // Allocate memory for the image
  unsigned char *image = malloc(*width * *height);
  if (image == NULL) {
    perror("Error allocating memory");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  if (fread(image, 1, *width * *height, fp) != *width * *height) {
    perror("Error reading image data");
    fclose(fp);
    return NULL;
  }

  // Close the file
  fclose(fp);

  // Return the image
  return image;
}

// Save the image to a file
void save_image(char *filename, unsigned char *image, int width, int height) {
  // Open the file
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("Error opening file");
    return;
  }

  // Write the header
  unsigned char header[14];
  header[0] = 'B';
  header[1] = 'M';
  header[2] = (unsigned char)(width & 0xFF);
  header[3] = (unsigned char)((width >> 8) & 0xFF);
  header[4] = (unsigned char)(height & 0xFF);
  header[5] = (unsigned char)((height >> 8) & 0xFF);
  header[6] = 0;
  header[7] = 0;
  header[8] = 0;
  header[9] = 0;
  header[10] = 0;
  header[11] = 0;
  header[12] = 24;
  header[13] = 0;
  if (fwrite(header, 1, 14, fp) != 14) {
    perror("Error writing header");
    fclose(fp);
    return;
  }

  // Write the image data
  if (fwrite(image, 1, width * height, fp) != width * height) {
    perror("Error writing image data");
    fclose(fp);
    return;
  }

  // Close the file
  fclose(fp);
}

// Embed the watermark in the image
void embed_watermark(unsigned char *image, int width, int height, unsigned char *watermark, int watermark_width, int watermark_height) {
  // Check the size of the watermark
  if (watermark_width > width || watermark_height > height) {
    fprintf(stderr, "Error: watermark too large\n");
    return;
  }

  // Embed the watermark in the image
  for (int i = 0; i < watermark_height; i++) {
    for (int j = 0; j < watermark_width; j++) {
      // Get the pixel value
      unsigned char pixel = image[(i * width) + j];

      // Get the watermark value
      unsigned char watermark_value = watermark[(i * watermark_width) + j];

      // Embed the watermark value in the pixel
      image[(i * width) + j] = (unsigned char)((pixel * (1 - THRESHOLD)) + (watermark_value * THRESHOLD));
    }
  }
}

// Extract the watermark from the image
unsigned char *extract_watermark(unsigned char *image, int width, int height, int watermark_width, int watermark_height) {
  // Allocate memory for the watermark
  unsigned char *watermark = malloc(watermark_width * watermark_height);
  if (watermark == NULL) {
    perror("Error allocating memory");
    return NULL;
  }

  // Extract the watermark from the image
  for (int i = 0; i < watermark_height; i++) {
    for (int j = 0; j < watermark_width; j++) {
      // Get the pixel value
      unsigned char pixel = image[(i * width) + j];

      // Get the watermark value
      watermark[(i * watermark_width) + j] = (unsigned char)((pixel / THRESHOLD) - 1);
    }
  }

  // Return the watermark
  return watermark;
}

// Main function
int main(int argc, char **argv) {
  // Check the number of arguments
  if (argc != 5) {
    fprintf(stderr, "Usage: %s <image file> <watermark file> <output file> <watermark width> <watermark height>\n", argv[0]);
    return 1;
  }

  // Load the image
  int width, height;
  unsigned char *image = load_image(argv[1], &width, &height);
  if (image == NULL) {
    return 1;
  }

  // Load the watermark
  unsigned char *watermark = load_image(argv[2], &width, &height);
  if (watermark == NULL) {
    return 1;
  }

  // Embed the watermark in the image
  embed_watermark(image, width, height, watermark, width, height);

  // Save the watermarked image
  save_image(argv[3], image, width, height);

  // Free the memory
  free(image);
  free(watermark);

  return 0;
}