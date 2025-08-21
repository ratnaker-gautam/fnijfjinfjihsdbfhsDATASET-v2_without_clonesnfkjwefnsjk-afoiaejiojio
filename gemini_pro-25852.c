//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Define the maximum number of characters in an ASCII art line.
#define MAX_LINE_LENGTH 80

// Define the maximum number of lines in an ASCII art image.
#define MAX_IMAGE_HEIGHT 50

// Define the maximum number of columns in an ASCII art image.
#define MAX_IMAGE_WIDTH 80

// Define the characters used to create the ASCII art image.
char characters[] = " .:-=+*#%@" ;

// Read an image from a file.
int readImage(char *filename, unsigned char *image, int width, int height) {
  // Open the image file.
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    return -1;
  }

  // Read the image header.
  unsigned char header[54];
  if (fread(header, sizeof(unsigned char), 54, file) != 54) {
    fclose(file);
    return -1;
  }

  // Check if the image is a valid BMP file.
  if (header[0] != 'B' || header[1] != 'M') {
    fclose(file);
    return -1;
  }

  // Get the image width and height.
  width = *(unsigned int *)&header[18];
  height = *(unsigned int *)&header[22];

  // Check if the image is too large.
  if (width > MAX_IMAGE_WIDTH || height > MAX_IMAGE_HEIGHT) {
    fclose(file);
    return -1;
  }

  // Read the image data.
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      image[i * width + j] = fgetc(file);
    }
  }

  // Close the image file.
  fclose(file);

  return 0;
}

// Convert an image to ASCII art.
char *imageToAsciiArt(unsigned char *image, int width, int height) {
  // Create an ASCII art image.
  char *asciiArt = malloc(MAX_IMAGE_HEIGHT * MAX_LINE_LENGTH * sizeof(char));

  // Convert each pixel in the image to an ASCII character.
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      // Get the pixel value.
      unsigned char pixel = image[i * width + j];

      // Convert the pixel value to an ASCII character.
      char character = characters[(int)(pixel / 256.0 * (sizeof(characters) - 1))];

      // Append the ASCII character to the ASCII art image.
      strncat(asciiArt, &character, 1);
    }

    // Append a newline character to the ASCII art image.
    strcat(asciiArt, "\n");
  }

  // Return the ASCII art image.
  return asciiArt;
}

// Print an ASCII art image to the console.
void printAsciiArt(char *asciiArt) {
  // Print each line of the ASCII art image to the console.
  char *line = strtok(asciiArt, "\n");
  while (line != NULL) {
    printf("%s\n", line);
    line = strtok(NULL, "\n");
  }
}

// Free the memory allocated for an ASCII art image.
void freeAsciiArt(char *asciiArt) {
  // Free the memory allocated for the ASCII art image.
  free(asciiArt);
}

// The main function.
int main(int argc, char *argv[]) {
  // Check if the user specified an image file.
  if (argc < 2) {
    printf("Usage: %s <image file>\n", argv[0]);
    return -1;
  }

  // Read the image from the file.
  unsigned char image[MAX_IMAGE_HEIGHT * MAX_IMAGE_WIDTH];
  int width, height;
  if (readImage(argv[1], image, &width, &height) != 0) {
    printf("Error reading image file.\n");
    return -1;
  }

  // Convert the image to ASCII art.
  char *asciiArt = imageToAsciiArt(image, width, height);

  // Print the ASCII art image to the console.
  printAsciiArt(asciiArt);

  // Free the memory allocated for the ASCII art image.
  freeAsciiArt(asciiArt);

  return 0;
}