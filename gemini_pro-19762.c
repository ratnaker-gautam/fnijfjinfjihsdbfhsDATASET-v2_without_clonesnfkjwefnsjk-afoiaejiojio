//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

int main() {
  // Read the image from a file
  char filename[50];
  printf("Enter the filename of the image: ");
  scanf("%s", filename);

  FILE *image = fopen(filename, "rb");
  if (image == NULL) {
    printf("Error opening the image file.\n");
    return 1;
  }

  // Get the image dimensions
  int width;
  int height;
  fread(&width, sizeof(int), 1, image);
  fread(&height, sizeof(int), 1, image);

  // Allocate memory for the image data
  unsigned char *data = (unsigned char *)malloc(width * height * 3);
  if (data == NULL) {
    printf("Error allocating memory for the image data.\n");
    fclose(image);
    return 1;
  }

  // Read the image data
  fread(data, sizeof(unsigned char), width * height * 3, image);
  fclose(image);

  // Convert the image to ASCII art
  char *art = (char *)malloc(width * height + 1);
  if (art == NULL) {
    printf("Error allocating memory for the ASCII art.\n");
    free(data);
    return 1;
  }

  for (int i = 0; i < width * height; i++) {
    // Get the RGB values of the pixel
    unsigned char r = data[i * 3 + 0];
    unsigned char g = data[i * 3 + 1];
    unsigned char b = data[i * 3 + 2];

    // Convert the RGB values to a grayscale value
    int gray = (r + g + b) / 3;

    // Get the ASCII character that corresponds to the grayscale value
    char c;
    if (gray < 32) {
      c = '@';
    } else if (gray < 64) {
      c = '%';
    } else if (gray < 96) {
      c = '#';
    } else if (gray < 128) {
      c = '&';
    } else if (gray < 160) {
      c = '+';
    } else if (gray < 192) {
      c = '*';
    } else if (gray < 224) {
      c = ':';
    } else {
      c = ' ';
    }

    // Store the ASCII character in the art array
    art[i] = c;
  }

  // Print the ASCII art to the console
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printf("%c", art[i * width + j]);
    }
    printf("\n");
  }

  // Free the memory that was allocated
  free(data);
  free(art);

  return 0;
}