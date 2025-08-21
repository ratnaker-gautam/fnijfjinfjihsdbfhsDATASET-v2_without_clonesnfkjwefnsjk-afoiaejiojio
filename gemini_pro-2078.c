//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum image size
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the ASCII characters to use
char *asciiChars = " .:-=+*#%@"
;

// Convert an image to ASCII art
void imageToAscii(char *filename) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Read the image header
  unsigned char header[10];
  fread(header, 10, 1, fp);

  // Check the image format
  if (header[0] != 'B' || header[1] != 'M') {
    perror("Error: Invalid image format");
    exit(1);
  }

  // Get the image width and height
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Check the image size
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    perror("Error: Image too large");
    exit(1);
  }

  // Allocate memory for the image data
  unsigned char *data = malloc(width * height * 3);
  if (data == NULL) {
    perror("Error allocating memory");
    exit(1);
  }

  // Read the image data
  fread(data, width * height * 3, 1, fp);

  // Close the image file
  fclose(fp);

  // Convert the image data to ASCII art
  char *asciiArt = malloc(width * height + 1);
  if (asciiArt == NULL) {
    perror("Error allocating memory");
    exit(1);
  }

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Get the pixel color
      int r = data[(y * width + x) * 3 + 2];
      int g = data[(y * width + x) * 3 + 1];
      int b = data[(y * width + x) * 3 + 0];

      // Convert the pixel color to grayscale
      int grayscale = (r + g + b) / 3;

      // Get the ASCII character for the grayscale value
      char c = asciiChars[grayscale / 32];

      // Add the ASCII character to the ASCII art string
      asciiArt[y * width + x] = c;
    }
  }

  // Add a newline character to the ASCII art string
  asciiArt[width * height] = '\0';

  // Print the ASCII art
  printf("%s", asciiArt);

  // Free the allocated memory
  free(data);
  free(asciiArt);
}

// Main function
int main(int argc, char *argv[]) {
  // Check the number of arguments
  if (argc != 2) {
    perror("Error: Invalid number of arguments");
    exit(1);
  }

  // Convert the image to ASCII art
  imageToAscii(argv[1]);

  return 0;
}