//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

// Define the number of ASCII characters to use
#define NUM_ASCII_CHARS 70

// Define the ASCII characters to use
char ascii_chars[] = " .,-:;!\"$&@";

// Convert an image to ASCII art
void image_to_ascii(char *filename) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    return;
  }

  // Read the image header
  unsigned char header[14];
  fread(header, sizeof(header), 1, fp);

  // Check if the image is a valid BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: Invalid BMP file\n");
    fclose(fp);
    return;
  }

  // Get the image width and height
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Check if the image is too large
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: Image too large\n");
    fclose(fp);
    return;
  }

  // Allocate memory for the image data
  unsigned char *data = (unsigned char *)malloc(width * height * 3);
  if (data == NULL) {
    perror("Error allocating memory");
    fclose(fp);
    return;
  }

  // Read the image data
  fread(data, width * height * 3, 1, fp);

  // Close the image file
  fclose(fp);

  // Convert the image data to ASCII art
  char *ascii_art = (char *)malloc(width * height);
  if (ascii_art == NULL) {
    perror("Error allocating memory");
    free(data);
    return;
  }

  for (int i = 0; i < width * height; i++) {
    // Get the average color of the pixel
    int r = data[i * 3];
    int g = data[i * 3 + 1];
    int b = data[i * 3 + 2];
    int avg = (r + g + b) / 3;

    // Convert the average color to an ASCII character
    int index = (int)((double)avg / 255 * (NUM_ASCII_CHARS - 1));
    ascii_art[i] = ascii_chars[index];
  }

  // Free the memory allocated for the image data
  free(data);

  // Print the ASCII art to the console
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printf("%c", ascii_art[i * width + j]);
    }
    printf("\n");
  }

  // Free the memory allocated for the ASCII art
  free(ascii_art);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has specified an image file
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Convert the image file to ASCII art
  image_to_ascii(argv[1]);

  return 0;
}