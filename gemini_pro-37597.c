//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Declare the function to convert an image to ASCII art
void image_to_ascii(char *filename);

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has provided a filename
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Convert the image to ASCII art
  image_to_ascii(argv[1]);

  return 0;
}

// Function to convert an image to ASCII art
void image_to_ascii(char *filename) {
  // Open the image file
  FILE *image_file = fopen(filename, "rb");
  if (image_file == NULL) {
    printf("Error opening image file: %s\n", filename);
    return;
  }

  // Get the image dimensions
  int width, height;
  fscanf(image_file, "%d %d", &width, &height);

  // Read the image data
  unsigned char *image_data = malloc(width * height * 3);
  fread(image_data, 1, width * height * 3, image_file);

  // Close the image file
  fclose(image_file);

  // Convert the image data to ASCII art
  char *ascii_art = malloc(width * height + 1);
  int index = 0;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      // Get the RGB values of the pixel
      unsigned char r = image_data[index++];
      unsigned char g = image_data[index++];
      unsigned char b = image_data[index++];

      // Convert the RGB values to a grayscale value
      double grayscale = 0.2126 * r + 0.7152 * g + 0.0722 * b;

      // Convert the grayscale value to an ASCII character
      char c;
      if (grayscale < 32) {
        c = ' ';
      } else if (grayscale < 64) {
        c = '.';
      } else if (grayscale < 96) {
        c = ',';
      } else if (grayscale < 128) {
        c = '-';
      } else if (grayscale < 160) {
        c = '~';
      } else if (grayscale < 192) {
        c = ':';
      } else if (grayscale < 224) {
        c = '=';
      } else {
        c = '#';
      }

      // Add the ASCII character to the ASCII art string
      ascii_art[index++] = c;
    }
    ascii_art[index++] = '\n';
  }

  // Print the ASCII art to the console
  printf("%s", ascii_art);

  // Free the memory allocated for the ASCII art string
  free(ascii_art);
}