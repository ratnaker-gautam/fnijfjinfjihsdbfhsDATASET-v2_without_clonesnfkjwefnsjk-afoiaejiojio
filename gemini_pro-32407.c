//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the ASCII characters used for the conversion
#define ASCII_CHARACTERS " .:-=+*#%@"

// Define the maximum width of the ASCII art
#define MAX_WIDTH 80

// Function to convert an image to ASCII art
void image_to_ascii(char *filename) {
  // Open the image file
  FILE *image_file = fopen(filename, "rb");
  if (image_file == NULL) {
    printf("Error opening the image file.\n");
    return;
  }

  // Read the image header
  unsigned char header[54];
  fread(header, sizeof(unsigned char), 54, image_file);

  // Get the image width and height
  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  // Check if the image is too wide
  if (width > MAX_WIDTH) {
    printf("The image is too wide. The maximum width is %d pixels.\n", MAX_WIDTH);
    return;
  }

  // Allocate memory for the image data
  unsigned char *image_data = (unsigned char *)malloc(width * height * 3);
  if (image_data == NULL) {
    printf("Error allocating memory for the image data.\n");
    return;
  }

  // Read the image data
  fread(image_data, sizeof(unsigned char), width * height * 3, image_file);

  // Close the image file
  fclose(image_file);

  // Convert the image data to ASCII art
  char *ascii_art = (char *)malloc(width * height + 1);
  if (ascii_art == NULL) {
    printf("Error allocating memory for the ASCII art.\n");
    return;
  }

  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      // Get the average of the RGB values
      int r = image_data[i * width * 3 + j * 3 + 0];
      int g = image_data[i * width * 3 + j * 3 + 1];
      int b = image_data[i * width * 3 + j * 3 + 2];
      int avg = (r + g + b) / 3;

      // Map the average value to an ASCII character
      int index = (int)floor((double)avg / 255 * (strlen(ASCII_CHARACTERS) - 1));
      ascii_art[i * width + j] = ASCII_CHARACTERS[index];
    }
    ascii_art[i * width + width] = '\n';
  }
  ascii_art[height * width] = '\0';

  // Print the ASCII art
  printf("%s", ascii_art);

  // Free the memory allocated for the image data and the ASCII art
  free(image_data);
  free(ascii_art);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has specified an image file
  if (argc < 2) {
    printf("Usage: %s <image_file>\n", argv[0]);
    return 1;
  }

  // Convert the image file to ASCII art
  image_to_ascii(argv[1]);

  return 0;
}