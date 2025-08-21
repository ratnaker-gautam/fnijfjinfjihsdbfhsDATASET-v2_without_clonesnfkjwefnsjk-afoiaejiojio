//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Futuristic Image Processing Engine initialization
void initEngine() {
  printf("Initiating Quantum Image Manipulation Protocol...");
  sleep(1); // Simulated boot time
  printf("Photon Accelerator Online.\n");
}

// Image Flipping subroutine
void flipImage(unsigned char *pixels, int width, int height) {
  printf("Executing Image Inversion Protocol...\n");
  for (int j = 0; j < height / 2; j++) {
    for (int i = 0; i < width; i++) {
      int idx1 = j * width + i;
      int idx2 = (height - j - 1) * width + i;
      unsigned char temp = pixels[idx1];
      pixels[idx1] = pixels[idx2];
      pixels[idx2] = temp;
    }
  }
  printf("Image Inversion Protocol Complete.\n");
}

// Brightness Adjustment subroutine
void adjustBrightness(unsigned char *pixels, int width, int height, int delta) {
  printf("Initiating Brightness Modulation Protocol...\n");
  for (int j = 0; j < height; j++) {
    for (int i = 0; i < width; i++) {
      int idx = j * width + i;
      int val = pixels[idx] + delta;
      pixels[idx] = val > 255 ? 255 : val < 0 ? 0 : val;
    }
  }
  printf("Brightness Modulation Protocol Complete.\n");
}

// Contrast Adjustment subroutine
void adjustContrast(unsigned char *pixels, int width, int height, int factor) {
  printf("Executing Contrast Enhancement Protocol...\n");
  for (int j = 0; j < height; j++) {
    for (int i = 0; i < width; i++) {
      int idx = j * width + i;
      double val = (double)(pixels[idx] - 128) * factor;
      val = val > 255 ? 255 : val < 0 ? 0 : val + 128;
      pixels[idx] = round(val);
    }
  }
  printf("Contrast Enhancement Protocol Complete.\n");
}

// Main Processing Unit
int main() {
  // Initialize the engine
  initEngine();

  // Load image data (simulated here)
  unsigned char pixels[] = {
    0,  0,  0,  0,  0,  0,  0,  0,
    0,  0, 255, 255, 255, 255, 0,  0,
    0,  0, 255, 255, 255, 255, 0,  0,
    0,  255, 255, 255, 255, 255, 255, 0,
    0,  255, 255, 255, 255, 255, 255, 0,
    0,  255, 255, 255, 255, 255, 255, 0,
    0,  0, 255, 255, 255, 255, 0,  0,
    0,  0,  0,  0,  0,  0,  0,  0
  };
  int width = 8;
  int height = 8;

  // Perform image flipping (comment out to skip)
  flipImage(pixels, width, height);

  // Perform brightness adjustment (comment out to skip)
  adjustBrightness(pixels, width, height, 50);

  // Perform contrast adjustment (comment out to skip)
  adjustContrast(pixels, width, height, 2);

  // Output the processed image (simulated here)
  printf("Displaying Processed Image...\n");
  for (int j = 0; j < height; j++) {
    for (int i = 0; i < width; i++) {
      printf("%3d ", pixels[j * width + i]);
    }
    printf("\n");
  }

  return 0;
}