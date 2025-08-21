//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum image size
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the ASCII character set
char *ascii_chars = " .,-~:;=*#%@";

// Define the function to convert an image to ASCII art
void image_to_ascii(char *filename) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", filename);
    return;
  }

  // Read the image header
  int width, height;
  fread(&width, 4, 1, fp);
  fread(&height, 4, 1, fp);

  // Check if the image is too large
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: image is too large\n");
    fclose(fp);
    return;
  }

  // Allocate memory for the image data
  unsigned char *data = malloc(width * height * 3);
  if (data == NULL) {
    fprintf(stderr, "Error: could not allocate memory for image data\n");
    fclose(fp);
    return;
  }

  // Read the image data
  fread(data, width * height * 3, 1, fp);

  // Close the image file
  fclose(fp);

  // Convert the image data to ASCII art
  char *ascii_art = malloc(width * height + 1);
  if (ascii_art == NULL) {
    fprintf(stderr, "Error: could not allocate memory for ASCII art\n");
    free(data);
    return;
  }

  // Loop through the image data
  for (int i = 0; i < width * height; i++) {
    // Get the RGB values of the pixel
    unsigned char r = data[i * 3 + 0];
    unsigned char g = data[i * 3 + 1];
    unsigned char b = data[i * 3 + 2];

    // Calculate the luminance of the pixel
    double luminance = 0.2126 * r + 0.7152 * g + 0.0722 * b;

    // Map the luminance to an ASCII character
    int index = (int)(luminance / 255.0 * (strlen(ascii_chars) - 1));
    ascii_art[i] = ascii_chars[index];
  }

  // Terminate the ASCII art string
  ascii_art[width * height] = '\0';

  // Print the ASCII art
  printf("%s\n", ascii_art);

  // Free the memory allocated for the image data and ASCII art
  free(data);
  free(ascii_art);
}

// Define the main function
int main(int argc, char *argv[]) {
  // Check if the user specified an image file
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Convert the image file to ASCII art
  image_to_ascii(argv[1]);

  return 0;
}