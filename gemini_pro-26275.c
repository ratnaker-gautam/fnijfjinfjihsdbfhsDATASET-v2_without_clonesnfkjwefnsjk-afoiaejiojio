//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the ASCII character set
const char *ASCII_CHARS = " .,-~:;=!*#%@";

// Get the width and height of the image
int get_image_dimensions(char *filename, int *width, int *height) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return -1;
  }

  // Read the image header
  unsigned char header[18];
  if (fread(header, 1, 18, fp) != 18) {
    fclose(fp);
    return -1;
  }

  // Check if the image is a BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fclose(fp);
    return -1;
  }

  // Get the width and height of the image
  *width = *(int *)&header[18];
  *height = *(int *)&header[22];

  // Close the image file
  fclose(fp);

  return 0;
}

// Convert the image to ASCII art
char *convert_image_to_ascii(char *filename) {
  // Get the width and height of the image
  int width, height;
  if (get_image_dimensions(filename, &width, &height) != 0) {
    return NULL;
  }

  // Allocate memory for the ASCII art
  char *ascii_art = malloc(width * height + 1);
  if (ascii_art == NULL) {
    return NULL;
  }

  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    free(ascii_art);
    return NULL;
  }

  // Read the image data
  unsigned char *data = malloc(width * height * 3);
  if (data == NULL) {
    fclose(fp);
    free(ascii_art);
    return NULL;
  }
  if (fread(data, 1, width * height * 3, fp) != width * height * 3) {
    fclose(fp);
    free(ascii_art);
    free(data);
    return NULL;
  }

  // Close the image file
  fclose(fp);

  // Convert the image data to ASCII art
  for (int i = 0; i < width * height; i++) {
    // Get the average color of the pixel
    int r = data[i * 3 + 2];
    int g = data[i * 3 + 1];
    int b = data[i * 3 + 0];
    int avg = (r + g + b) / 3;

    // Get the ASCII character that corresponds to the average color
    int index = avg * (strlen(ASCII_CHARS) - 1) / 255;
    ascii_art[i] = ASCII_CHARS[index];
  }

  // Add a newline character to the end of the ASCII art
  ascii_art[width * height] = '\0';

  // Free the memory allocated for the image data
  free(data);

  // Return the ASCII art
  return ascii_art;
}

// Print the ASCII art to the console
void print_ascii_art(char *ascii_art) {
  printf("%s", ascii_art);
}

// Free the memory allocated for the ASCII art
void free_ascii_art(char *ascii_art) {
  free(ascii_art);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user specified an image file
  if (argc < 2) {
    printf("Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Convert the image to ASCII art
  char *ascii_art = convert_image_to_ascii(argv[1]);
  if (ascii_art == NULL) {
    printf("Error converting image to ASCII art.\n");
    return 1;
  }

  // Print the ASCII art to the console
  print_ascii_art(ascii_art);

  // Free the memory allocated for the ASCII art
  free_ascii_art(ascii_art);

  return 0;
}