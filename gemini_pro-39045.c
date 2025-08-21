//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum image size
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the number of ASCII characters to use
#define NUM_ASCII_CHARS 70

// Define the ASCII characters to use
char ascii_chars[] = " .,-~:;=*#%@";

// Convert an image to ASCII art
void image_to_ascii(char *filename) {
  // Open the image file
  FILE *image_file = fopen(filename, "rb");
  if (image_file == NULL) {
    perror("Error opening image file");
    return;
  }

  // Read the image header
  int width, height;
  fread(&width, sizeof(int), 1, image_file);
  fread(&height, sizeof(int), 1, image_file);

  // Check if the image is too large
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: Image is too large (%dx%d)\n", width, height);
    fclose(image_file);
    return;
  }

  // Allocate memory for the image data
  unsigned char *image_data = malloc(width * height * 3);
  if (image_data == NULL) {
    perror("Error allocating memory for image data");
    fclose(image_file);
    return;
  }

  // Read the image data
  fread(image_data, sizeof(unsigned char), width * height * 3, image_file);

  // Close the image file
  fclose(image_file);

  // Convert the image data to ASCII art
  char *ascii_art = malloc(width * height + 1);
  if (ascii_art == NULL) {
    perror("Error allocating memory for ASCII art");
    free(image_data);
    return;
  }

  int i, j, k;
  for (i = 0; i < height; i++) {
    for (j = 0; j < width; j++) {
      // Calculate the average RGB value of the pixel
      int r = image_data[(i * width + j) * 3 + 0];
      int g = image_data[(i * width + j) * 3 + 1];
      int b = image_data[(i * width + j) * 3 + 2];
      int avg = (r + g + b) / 3;

      // Map the average RGB value to an ASCII character
      int index = (int)round((double)avg / 255.0 * (NUM_ASCII_CHARS - 1));
      ascii_art[i * width + j] = ascii_chars[index];
    }
  }

  // Add a newline character to the end of the ASCII art
  ascii_art[width * height] = '\n';

  // Print the ASCII art to the console
  printf("%s", ascii_art);

  // Free the memory allocated for the image data and the ASCII art
  free(image_data);
  free(ascii_art);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has specified an image file
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Convert the image file to ASCII art
  image_to_ascii(argv[1]);

  return 0;
}