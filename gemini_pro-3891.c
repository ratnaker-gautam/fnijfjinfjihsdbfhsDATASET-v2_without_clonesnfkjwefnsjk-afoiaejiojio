//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

// Define the ASCII character set
char *ascii_chars = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\|()1{}[]?-_+~<>i!lI;:,\"^`'. ";

// Convert an image to ASCII art
char *image_to_ascii(const char *filename) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening image file");
    return NULL;
  }

  // Read the image header
  int width, height;
  fread(&width, sizeof(int), 1, fp);
  fread(&height, sizeof(int), 1, fp);

  // Check if the image is too large
  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: Image is too large\n");
    fclose(fp);
    return NULL;
  }

  // Read the image data
  unsigned char *data = malloc(width * height * 3);
  fread(data, sizeof(unsigned char), width * height * 3, fp);

  // Close the image file
  fclose(fp);

  // Convert the image data to ASCII art
  char *ascii_art = malloc(width * height + 1);
  for (int i = 0; i < width * height; i++) {
    // Calculate the average intensity of the pixel
    int intensity = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3;

    // Map the intensity to an ASCII character
    ascii_art[i] = ascii_chars[intensity / 16];
  }

  // Add a newline character to the end of the ASCII art
  ascii_art[width * height] = '\n';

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
  // Check if the user has provided an image file
  if (argc != 2) {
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

  // Free the memory allocated for the ASCII art
  free_ascii_art(ascii_art);

  return 0;
}