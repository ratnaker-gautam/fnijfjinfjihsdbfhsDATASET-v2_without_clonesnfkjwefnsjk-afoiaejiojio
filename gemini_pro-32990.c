//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: irregular
// Digital Watermarking Example

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// Define the image size
#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256

// Define the watermark size
#define WATERMARK_WIDTH 32
#define WATERMARK_HEIGHT 32

// Define the watermark data
unsigned char watermark[WATERMARK_WIDTH * WATERMARK_HEIGHT];

// Define the image data
unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];

// Define the DCT matrix
double dct_matrix[IMAGE_WIDTH * IMAGE_HEIGHT][IMAGE_WIDTH * IMAGE_HEIGHT];

// Define the watermark strength
double watermark_strength = 0.5;

// Function to read the image data from a file
int read_image(char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return -1;
  }

  fread(image, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, fp);
  fclose(fp);

  return 0;
}

// Function to write the image data to a file
int write_image(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    return -1;
  }

  fwrite(image, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, fp);
  fclose(fp);

  return 0;
}

// Function to read the watermark data from a file
int read_watermark(char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return -1;
  }

  fread(watermark, sizeof(unsigned char), WATERMARK_WIDTH * WATERMARK_HEIGHT, fp);
  fclose(fp);

  return 0;
}

// Function to write the watermark data to a file
int write_watermark(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    return -1;
  }

  fwrite(watermark, sizeof(unsigned char), WATERMARK_WIDTH * WATERMARK_HEIGHT, fp);
  fclose(fp);

  return 0;
}

// Function to compute the DCT matrix
void compute_dct_matrix() {
  for (int u = 0; u < IMAGE_WIDTH; u++) {
    for (int v = 0; v < IMAGE_HEIGHT; v++) {
      for (int x = 0; x < IMAGE_WIDTH; x++) {
        for (int y = 0; y < IMAGE_HEIGHT; y++) {
          dct_matrix[u * IMAGE_WIDTH + v][x * IMAGE_WIDTH + y] =
              cos((M_PI * (2 * x + 1) * u) / (2 * IMAGE_WIDTH)) *
              cos((M_PI * (2 * y + 1) * v) / (2 * IMAGE_HEIGHT));
        }
      }
    }
  }
}

// Function to watermark the image
void watermark_image() {
  // Compute the DCT of the image
  double dct_image[IMAGE_WIDTH * IMAGE_HEIGHT];
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    for (int j = 0; j < IMAGE_WIDTH * IMAGE_HEIGHT; j++) {
      dct_image[i] += image[j] * dct_matrix[i][j];
    }
  }

  // Embed the watermark in the DCT of the image
  for (int u = 0; u < WATERMARK_WIDTH; u++) {
    for (int v = 0; v < WATERMARK_HEIGHT; v++) {
      dct_image[u * IMAGE_WIDTH + v] += watermark[u * WATERMARK_WIDTH + v] * watermark_strength;
    }
  }

  // Compute the inverse DCT of the watermarked image
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    for (int j = 0; j < IMAGE_WIDTH * IMAGE_HEIGHT; j++) {
      image[i] += dct_image[j] * dct_matrix[j][i];
    }
  }
}

// Function to extract the watermark from the image
void extract_watermark() {
  // Compute the DCT of the watermarked image
  double dct_image[IMAGE_WIDTH * IMAGE_HEIGHT];
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    for (int j = 0; j < IMAGE_WIDTH * IMAGE_HEIGHT; j++) {
      dct_image[i] += image[j] * dct_matrix[i][j];
    }
  }

  // Extract the watermark from the DCT of the image
  for (int u = 0; u < WATERMARK_WIDTH; u++) {
    for (int v = 0; v < WATERMARK_HEIGHT; v++) {
      watermark[u * WATERMARK_WIDTH + v] = dct_image[u * IMAGE_WIDTH + v] / watermark_strength;
    }
  }
}

// Main function
int main(int argc, char *argv[]) {
  if (argc != 5) {
    printf("Usage: %s <input_image> <watermark> <output_image> <extract>\n", argv[0]);
    return -1;
  }

  // Read the image data
  if (read_image(argv[1]) != 0) {
    printf("Error reading image %s\n", argv[1]);
    return -1;
  }

  // Read the watermark data
  if (read_watermark(argv[2]) != 0) {
    printf("Error reading watermark %s\n", argv[2]);
    return -1;
  }

  // Compute the DCT matrix
  compute_dct_matrix();

  // Watermark the image
  if (strcmp(argv[4], "watermark") == 0) {
    watermark_image();
  } else if (strcmp(argv[4], "extract") == 0) {
    extract_watermark();
  } else {
    printf("Invalid operation: %s\n", argv[4]);
    return -1;
  }

  // Write the watermarked image data
  if (write_image(argv[3]) != 0) {
    printf("Error writing image %s\n", argv[3]);
    return -1;
  }

  // Write the watermark data
  if (strcmp(argv[4], "watermark") == 0) {
    if (write_watermark("watermark.raw") != 0) {
      printf("Error writing watermark watermark.raw\n");
      return -1;
    }
  }

  return 0;
}