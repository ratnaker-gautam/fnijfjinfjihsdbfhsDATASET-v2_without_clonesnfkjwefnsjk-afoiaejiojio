//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 80

// Grayscale values
#define BLACK 0
#define WHITE 255

// ASCII characters used for conversion
char *ascii_chars = " .:-=+*#%@"
                     ".,-=+:;!&#";

// Function to convert an image to ASCII art
char *image_to_ascii(const char *filename) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening image file");
    return NULL;
  }

  // Read the image header
  unsigned char header[54];
  if (fread(header, sizeof(header), 1, fp) != 1) {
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
  unsigned int width = *(unsigned int *)&header[18];
  unsigned int height = *(unsigned int *)&header[22];

  // Check if the image is too large
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: Image is too large\n");
    fclose(fp);
    return NULL;
  }

  // Allocate memory for the image data
  unsigned char *data = malloc(width * height);
  if (data == NULL) {
    perror("Error allocating memory for image data");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  if (fread(data, width * height, 1, fp) != 1) {
    perror("Error reading image data");
    free(data);
    fclose(fp);
    return NULL;
  }

  // Close the image file
  fclose(fp);

  // Convert the image data to ASCII art
  char *ascii_art = malloc(width * height + 1);
  if (ascii_art == NULL) {
    perror("Error allocating memory for ASCII art");
    free(data);
    return NULL;
  }

  int index = 0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int gray_value = data[y * width + x];
      int ascii_index = gray_value * (strlen(ascii_chars) - 1) / 255;
      ascii_art[index++] = ascii_chars[ascii_index];
    }
    ascii_art[index++] = '\n';
  }

  // Add a null terminator to the end of the ASCII art string
  ascii_art[index] = '\0';

  // Free the image data
  free(data);

  // Return the ASCII art string
  return ascii_art;
}

// Function to print the ASCII art to the console
void print_ascii_art(char *ascii_art) {
  // Print the ASCII art to the console
  printf("%s", ascii_art);

  // Free the ASCII art string
  free(ascii_art);
}

// Main function
int main(int argc, char **argv) {
  // Check if the user has specified an image file
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Convert the image file to ASCII art
  char *ascii_art = image_to_ascii(argv[1]);
  if (ascii_art == NULL) {
    return 1;
  }

  // Print the ASCII art to the console
  print_ascii_art(ascii_art);

  return 0;
}