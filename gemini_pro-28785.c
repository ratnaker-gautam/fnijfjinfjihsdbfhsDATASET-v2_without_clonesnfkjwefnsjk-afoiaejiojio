//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Our trusty image manipulation functions
void flipImage(unsigned char* image, int width, int height);
void adjustBrightness(unsigned char* image, int width, int height, int adjustment);
void adjustContrast(unsigned char* image, int width, int height, double contrast);

int main() {
  // Unveil our canvas: a majestic 512x512 grayscale image
  const int width = 512, height = 512;
  unsigned char image[width * height];

  // Populate the canvas with captivating pixels
  for (int i = 0; i < width * height; i++) {
    image[i] = rand() % 256;
  }

  // Let's twirl our magic wand and flip the image!
  flipImage(image, width, height);
  printf("Behold, the flipped image!\n");

  // Now, let's illuminate or dim the image with a touch of brightness adjustment
  adjustBrightness(image, width, height, -50);
  printf("Brightness lowered, lending a mysterious ambiance.\n");
  adjustBrightness(image, width, height, 50);
  printf("Brightness enhanced, illuminating the depths of the image.\n");

  // Time to add some oomph with contrast adjustment
  adjustContrast(image, width, height, 1.5);
  printf("Contrast amplified, revealing hidden details.\n");
  adjustContrast(image, width, height, 0.5);
  printf("Contrast dampened, creating a dreamy, ethereal effect.\n");

  // Display our masterpiece to the world
  printf("Your image is ready to conquer the digital realm!\n");

  return 0;
}

// Flip the image horizontally
void flipImage(unsigned char* image, int width, int height) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width / 2; x++) {
      unsigned char temp = image[y * width + x];
      image[y * width + x] = image[y * width + width - 1 - x];
      image[y * width + width - 1 - x] = temp;
    }
  }
}

// Adjust the image brightness by increasing or decreasing each pixel's value
void adjustBrightness(unsigned char* image, int width, int height, int adjustment) {
  for (int i = 0; i < width * height; i++) {
    image[i] = image[i] + adjustment;
    if (image[i] < 0) image[i] = 0;
    if (image[i] > 255) image[i] = 255;
  }
}

// Adjust the image contrast by scaling the difference between each pixel's value and the midpoint (128)
void adjustContrast(unsigned char* image, int width, int height, double contrast) {
  for (int i = 0; i < width * height; i++) {
    image[i] = 128 + contrast * (image[i] - 128);
    if (image[i] < 0) image[i] = 0;
    if (image[i] > 255) image[i] = 255;
  }
}