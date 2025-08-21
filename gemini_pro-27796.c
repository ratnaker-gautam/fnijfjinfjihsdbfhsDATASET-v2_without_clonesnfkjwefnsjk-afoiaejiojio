//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: recursive
#include <stdio.h>
#include <math.h>

// Embed the watermark in the host image
void embedWatermark(int *hostImage, int *watermark, int width, int height) {
  // Iterate over the pixels in the host image
  for (int i = 0; i < width * height; i++) {
    // Extract the least significant bit of the host image pixel
    int hostLSB = hostImage[i] & 1;

    // Embed the watermark bit in the least significant bit of the host image pixel
    hostImage[i] = (hostImage[i] & ~1) | (watermark[i] & 1);

    // If the watermark bit is different from the host LSB, increment the error count
    if (hostLSB != (watermark[i] & 1)) {
      // Calculate the error as the absolute difference between the host LSB and the watermark bit
      int error = abs(hostLSB - (watermark[i] & 1));

      // Calculate the new host LSB by adding the error to the host LSB
      int newHostLSB = hostLSB + error;

      // If the new host LSB is greater than 1, set it to 1
      if (newHostLSB > 1) {
        newHostLSB = 1;
      }

      // If the new host LSB is less than 0, set it to 0
      if (newHostLSB < 0) {
        newHostLSB = 0;
      }

      // Set the host LSB to the new host LSB
      hostImage[i] = (hostImage[i] & ~1) | newHostLSB;
    }
  }
}

// Extract the watermark from the host image
void extractWatermark(int *hostImage, int *watermark, int width, int height) {
  // Iterate over the pixels in the host image
  for (int i = 0; i < width * height; i++) {
    // Extract the least significant bit of the host image pixel
    int hostLSB = hostImage[i] & 1;

    // Set the corresponding bit in the watermark to the host LSB
    watermark[i] = (watermark[i] & ~1) | hostLSB;
  }
}

// Generate a random watermark
void generateWatermark(int *watermark, int size) {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random watermark
  for (int i = 0; i < size; i++) {
    watermark[i] = rand() % 2;
  }
}

// Print the watermark
void printWatermark(int *watermark, int size) {
  // Iterate over the bits in the watermark
  for (int i = 0; i < size; i++) {
    // Print the bit
    printf("%d", watermark[i]);
  }

  // Print a newline
  printf("\n");
}

// Main function
int main() {
  // Define the host image
  int hostImage[] = {
    0, 1, 0, 1,
    1, 0, 1, 0,
    0, 1, 0, 1,
    1, 0, 1, 0
  };

  // Define the watermark
  int watermark[] = {
    0, 1, 1, 0,
    1, 0, 0, 1,
    0, 1, 1, 0,
    1, 0, 0, 1
  };

  // Embed the watermark in the host image
  embedWatermark(hostImage, watermark, 4, 4);

  // Extract the watermark from the host image
  int extractedWatermark[16];
  extractWatermark(hostImage, extractedWatermark, 4, 4);

  // Print the original watermark
  printf("Original watermark:\n");
  printWatermark(watermark, 16);

  // Print the extracted watermark
  printf("Extracted watermark:\n");
  printWatermark(extractedWatermark, 16);

  return 0;
}