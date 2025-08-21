//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Our trusty image represented as a 2D array of pixels
unsigned char image[256][256];

// Function to flip the image horizontally
void flip_horizontal() {
  int width = 256;
  int height = 256;

  // Iterate over each row
  for (int i = 0; i < height; i++) {
    // Iterate over each column (halfway through to avoid flipping twice)
    for (int j = 0; j < width / 2; j++) {
      // Swap the pixels on the left and right sides
      unsigned char temp = image[i][j];
      image[i][j] = image[i][width - j - 1];
      image[i][width - j - 1] = temp;
    }
  }
}

// Function to change the image's brightness by a given amount
void change_brightness(int brightness) {
  int width = 256;
  int height = 256;

  // Iterate over each pixel
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      // Add the brightness to the pixel value, clamping to 0-255
      image[i][j] = (image[i][j] + brightness) % 256;
    }
  }
}

// Function to change the image's contrast by a given amount
void change_contrast(int contrast) {
  int width = 256;
  int height = 256;

  // Iterate over each pixel
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      // Calculate the new pixel value using the contrast formula
      image[i][j] = ((image[i][j] - 128) * contrast / 128) + 128;
    }
  }
}

int main() {
  // Load the image into our trusty 2D array
  FILE *fp = fopen("image.bmp", "rb");
  fread(image, sizeof(image), 1, fp);
  fclose(fp);

  // Let's flip the image horizontally for a touch of trickiness
  flip_horizontal();

  // Now, let's brighten it up by 50 to make it sparkle
  change_brightness(50);

  // And finally, a dash of contrast to add some drama
  change_contrast(150);

  // Output the modified image to a new file
  fp = fopen("modified_image.bmp", "wb");
  fwrite(image, sizeof(image), 1, fp);
  fclose(fp);

  return 0;
}