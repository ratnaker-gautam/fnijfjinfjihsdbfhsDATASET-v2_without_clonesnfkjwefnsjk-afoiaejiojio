//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum image size
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the ASCII character set
const char *ASCII_CHARS = " .:-=+*#%@";

// Define the number of ASCII characters to use
const int NUM_ASCII_CHARS = 11;

// Load an image from a file
unsigned char *load_image(char *filename, int *width, int *height) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening image file");
    return NULL;
  }

  // Read the image header
  unsigned char header[18];
  if (fread(header, 1, 18, fp) != 18) {
    perror("Error reading image header");
    fclose(fp);
    return NULL;
  }

  // Check if the image is a valid BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: Invalid BMP file\n");
    fclose(fp);
    return NULL;
  }

  // Get the image width and height
  *width = header[18] + (header[19] << 8);
  *height = header[22] + (header[23] << 8);

  // Check if the image is too large
  if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
    fprintf(stderr, "Error: Image too large\n");
    fclose(fp);
    return NULL;
  }

  // Allocate memory for the image data
  unsigned char *data = malloc(*width * *height);
  if (data == NULL) {
    perror("Error allocating memory for image data");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  if (fread(data, 1, *width * *height, fp) != *width * *height) {
    perror("Error reading image data");
    fclose(fp);
    free(data);
    return NULL;
  }

  // Close the image file
  fclose(fp);

  // Return the image data
  return data;
}

// Convert an image to ASCII art
char *image_to_ascii(unsigned char *data, int width, int height) {
  // Allocate memory for the ASCII art
  char *ascii = malloc(width * height);
  if (ascii == NULL) {
    perror("Error allocating memory for ASCII art");
    return NULL;
  }

  // Convert the image data to ASCII art
  for (int i = 0; i < width * height; i++) {
    // Get the pixel value
    unsigned char pixel = data[i];

    // Get the ASCII character corresponding to the pixel value
    int index = (int)floor(pixel * (NUM_ASCII_CHARS - 1) / 255.0);
    ascii[i] = ASCII_CHARS[index];
  }

  // Return the ASCII art
  return ascii;
}

// Save the ASCII art to a file
void save_ascii(char *ascii, int width, int height, char *filename) {
  // Open the ASCII art file
  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("Error opening ASCII art file");
    return;
  }

  // Write the ASCII art to the file
  for (int i = 0; i < height; i++) {
    fwrite(ascii + i * width, 1, width, fp);
    fputc('\n', fp);
  }

  // Close the ASCII art file
  fclose(fp);
}

// Main function
int main(int argc, char **argv) {
  // Check if the user has provided an image file name
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <input_image> <output_ascii>\n", argv[0]);
    return 1;
  }

  // Load the image
  int width, height;
  unsigned char *data = load_image(argv[1], &width, &height);
  if (data == NULL) {
    return 1;
  }

  // Convert the image to ASCII art
  char *ascii = image_to_ascii(data, width, height);
  if (ascii == NULL) {
    free(data);
    return 1;
  }

  // Save the ASCII art to a file
  save_ascii(ascii, width, height, argv[2]);

  // Free the memory allocated for the image data and ASCII art
  free(data);
  free(ascii);

  return 0;
}