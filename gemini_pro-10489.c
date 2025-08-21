//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 100
#define MAX_HEIGHT 100

// Define the characters used to represent different shades of gray
char *shades = " .:-=+*#%@";

// Convert an image to ASCII art
char *image_to_ascii(char *filename) {
  // Open the image file
  FILE *image = fopen(filename, "rb");
  if (image == NULL) {
    perror("Error opening image file");
    return NULL;
  }

  // Read the image header
  unsigned char header[54];
  if (fread(header, sizeof(unsigned char), 54, image) != 54) {
    perror("Error reading image header");
    fclose(image);
    return NULL;
  }

  // Check if the image is a valid BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: Invalid BMP file\n");
    fclose(image);
    return NULL;
  }

  // Get the image dimensions
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Check if the image dimensions are within the maximum size
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: Image dimensions too large\n");
    fclose(image);
    return NULL;
  }

  // Allocate memory for the image data
  unsigned char *data = malloc(width * height);
  if (data == NULL) {
    perror("Error allocating memory for image data");
    fclose(image);
    return NULL;
  }

  // Read the image data
  if (fread(data, sizeof(unsigned char), width * height, image) != width * height) {
    perror("Error reading image data");
    fclose(image);
    free(data);
    return NULL;
  }

  // Close the image file
  fclose(image);

  // Convert the image data to ASCII art
  char *ascii = malloc((width + 1) * height);
  if (ascii == NULL) {
    perror("Error allocating memory for ASCII art");
    free(data);
    return NULL;
  }

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Get the average gray value of the pixel
      unsigned char gray = (data[y * width + x] + data[y * width + x + 1] + data[y * width + x + 2]) / 3;

      // Find the closest shade of gray in the shades array
      char shade = shades[gray / 32];

      // Append the shade to the ASCII art string
      ascii[y * (width + 1) + x] = shade;
    }

    // Append a newline character to the ASCII art string
    ascii[y * (width + 1) + width] = '\n';
  }

  // Free the image data
  free(data);

  // Return the ASCII art string
  return ascii;
}

// Save the ASCII art to a file
void save_ascii(char *ascii, char *filename) {
  // Open the ASCII art file
  FILE *ascii_file = fopen(filename, "w");
  if (ascii_file == NULL) {
    perror("Error opening ASCII art file");
    free(ascii);
    return;
  }

  // Write the ASCII art to the file
  if (fwrite(ascii, sizeof(char), strlen(ascii), ascii_file) != strlen(ascii)) {
    perror("Error writing ASCII art to file");
    fclose(ascii_file);
    free(ascii);
    return;
  }

  // Close the ASCII art file
  fclose(ascii_file);

  // Free the ASCII art string
  free(ascii);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user specified an input image file
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <input image file>\n", argv[0]);
    return 1;
  }

  // Convert the image to ASCII art
  char *ascii = image_to_ascii(argv[1]);
  if (ascii == NULL) {
    return 1;
  }

  // Save the ASCII art to a file
  save_ascii(ascii, "ascii.txt");

  return 0;
}