//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the characters used to create the ASCII art
char *characters = " .:-=+*#%@";

// Read the image data from a file
unsigned char *read_image(char *filename, int *width, int *height) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    return NULL;
  }

  // Read the header information
  unsigned char header[54];
  if (fread(header, 1, 54, fp) != 54) {
    perror("Error reading header");
    fclose(fp);
    return NULL;
  }

  // Check if the file is a valid BMP file
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: Invalid BMP file\n");
    fclose(fp);
    return NULL;
  }

  // Get the width and height of the image
  *width = *(int *)&header[18];
  *height = *(int *)&header[22];

  // Allocate memory for the image data
  unsigned char *data = (unsigned char *)malloc(*width * *height);
  if (data == NULL) {
    perror("Error allocating memory");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  if (fread(data, 1, *width * *height, fp) != *width * *height) {
    perror("Error reading image data");
    fclose(fp);
    return NULL;
  }

  // Close the file
  fclose(fp);

  // Return the image data
  return data;
}

// Convert the image data to ASCII art
char *convert_image(unsigned char *data, int width, int height) {
  // Allocate memory for the ASCII art
  char *art = (char *)malloc(width * height + 1);
  if (art == NULL) {
    perror("Error allocating memory");
    return NULL;
  }

  // Convert the image data to ASCII art
  for (int i = 0; i < width * height; i++) {
    // Get the brightness of the pixel
    int brightness = data[i];

    // Find the character that corresponds to the brightness
    int index = (int)floor(brightness / 255.0 * (strlen(characters) - 1));

    // Store the character in the ASCII art
    art[i] = characters[index];
  }

  // Add a newline character to the end of the ASCII art
  art[width * height] = '\n';

  // Return the ASCII art
  return art;
}

// Write the ASCII art to a file
void write_art(char *art, char *filename) {
  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("Error opening file");
    return;
  }

  // Write the ASCII art to the file
  fputs(art, fp);

  // Close the file
  fclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user specified an input file
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
    return 1;
  }

  // Read the image data from the file
  int width, height;
  unsigned char *data = read_image(argv[1], &width, &height);
  if (data == NULL) {
    return 1;
  }

  // Convert the image data to ASCII art
  char *art = convert_image(data, width, height);
  if (art == NULL) {
    return 1;
  }

  // Write the ASCII art to a file
  write_art(art, "output.txt");

  // Free the memory allocated for the image data and the ASCII art
  free(data);
  free(art);

  return 0;
}