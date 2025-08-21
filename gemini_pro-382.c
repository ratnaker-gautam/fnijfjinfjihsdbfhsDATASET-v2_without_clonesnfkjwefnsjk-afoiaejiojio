//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Image to ASCII converter
int main(int argc, char *argv[]) {
  // Check for valid arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the image file
  FILE *image_file = fopen(argv[1], "rb");
  if (image_file == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  // Read the image header
  unsigned char header[54];
  if (fread(header, sizeof(header), 1, image_file) != 1) {
    perror("fread (header)");
    fclose(image_file);
    return EXIT_FAILURE;
  }

  // Check if it is a valid BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "%s is not a valid BMP file\n", argv[1]);
    fclose(image_file);
    return EXIT_FAILURE;
  }

  // Get the image dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Create an array to store the pixel data
  unsigned char *data = malloc(width * height * 3);
  if (data == NULL) {
    perror("malloc");
    fclose(image_file);
    return EXIT_FAILURE;
  }

  // Read the pixel data
  if (fread(data, width * height * 3, 1, image_file) != 1) {
    perror("fread (data)");
    fclose(image_file);
    free(data);
    return EXIT_FAILURE;
  }

  // Close the image file
  fclose(image_file);

  // Convert the image to ASCII art
  char *art = malloc(width * height + 1);
  if (art == NULL) {
    perror("malloc");
    free(data);
    return EXIT_FAILURE;
  }

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Get the pixel color
      unsigned char r = data[(y * width + x) * 3 + 2];
      unsigned char g = data[(y * width + x) * 3 + 1];
      unsigned char b = data[(y * width + x) * 3 + 0];

      // Convert the color to a grayscale value
      unsigned char gray = (r + g + b) / 3;

      // Convert the grayscale value to an ASCII character
      char c;
      if (gray < 64) {
        c = '#';
      } else if (gray < 128) {
        c = '%';
      } else if (gray < 192) {
        c = '*';
      } else {
        c = ' ';
      }

      // Add the character to the art array
      art[y * width + x] = c;
    }

    // Add a newline character to the end of the line
    art[y * width + width] = '\n';
  }

  // Print the ASCII art
  printf("%s", art);

  // Free the memory
  free(art);
  free(data);

  return EXIT_SUCCESS;
}