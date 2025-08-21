//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256

// Array to store the image data
unsigned char image_data[IMAGE_WIDTH * IMAGE_HEIGHT];

// Array to store the ASCII art representation of the image
char ascii_art[IMAGE_WIDTH * IMAGE_HEIGHT];

// Function to convert an image to ASCII art
void image_to_ascii_art() {
  // Loop through each pixel in the image
  for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
    // Get the brightness of the pixel
    int brightness = image_data[i];

    // Convert the brightness to an ASCII character
    char ascii_char;
    if (brightness < 32) ascii_char = ' ';
    else if (brightness < 64) ascii_char = '.';
    else if (brightness < 96) ascii_char = ',';
    else if (brightness < 128) ascii_char = ';';
    else if (brightness < 160) ascii_char = ':';
    else if (brightness < 192) ascii_char = '=';
    else if (brightness < 224) ascii_char = '+';
    else ascii_char = '#';

    // Store the ASCII character in the ASCII art array
    ascii_art[i] = ascii_char;
  }
}

// Function to print the ASCII art representation of the image
void print_ascii_art() {
  // Loop through each line of the ASCII art
  for (int i = 0; i < IMAGE_HEIGHT; i++) {
    // Print the line of ASCII art
    printf("%s\n", ascii_art + i * IMAGE_WIDTH);
  }
}

// Main function
int main() {
  // Load the image data from a file
  FILE *image_file = fopen("image.bmp", "rb");
  if (image_file == NULL) {
    fprintf(stderr, "Error opening image file\n");
    return 1;
  }

  fread(image_data, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, image_file);
  fclose(image_file);

  // Convert the image to ASCII art
  image_to_ascii_art();

  // Print the ASCII art representation of the image
  print_ascii_art();

  return 0;
}