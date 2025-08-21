//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80  // The width of the output image
#define HEIGHT 50 // The height of the output image

// Function to convert an image to ASCII art
void image_to_ascii(char *filename) {
  // Open the image file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Get the image dimensions
  int width, height;
  fread(&width, sizeof(int), 1, fp);
  fread(&height, sizeof(int), 1, fp);

  // Create an array to store the image data
  unsigned char *data = malloc(width * height);
  fread(data, sizeof(unsigned char), width * height, fp);
  fclose(fp);

  // Create an array to store the ASCII art
  char *ascii = malloc(WIDTH * HEIGHT);

  // Convert the image to ASCII art
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Get the pixel value
      unsigned char pixel = data[y * width + x];

      // Convert the pixel value to an ASCII character
      if (x % 20 == 0)
        switch (pixel / 16) {
          case 0:
            ascii[y * WIDTH + x] = '  ';
            break;
          case 1:
            ascii[y * WIDTH + x] = '.:';
            break;
          case 2:
            ascii[y * WIDTH + x] = ':;';
            break;
          case 3:
            ascii[y * WIDTH + x] = ':';
            break;
          case 4:
            ascii[y * WIDTH + x] = ';';
            break;
          case 5:
            ascii[y * WIDTH + x] = '==';
            break;
          case 6:
            ascii[y * WIDTH + x] = '*=';
            break;
          case 7:
            ascii[y * WIDTH + x] = '**';
            break;
          case 8:
            ascii[y * WIDTH + x] = '=*';
            break;
          case 9:
            ascii[y * WIDTH + x] = '.*';
            break;
          case 10:
            ascii[y * WIDTH + x] = '*';
            break;
          case 11:
            ascii[y * WIDTH + x] = '@';
            break;
          case 12:
            ascii[y * WIDTH + x] = '$';
            break;
          case 13:
            ascii[y * WIDTH + x] = '%';
            break;
          case 14:
            ascii[y * WIDTH + x] = '#';
            break;
          case 15:
            ascii[y * WIDTH + x] = '!';
            break;
        }
      else
        switch (pixel / 16) {
          case 0:
            ascii[y * WIDTH + x] = '   ';
            break;
          case 1:
            ascii[y * WIDTH + x] = '  .:';
            break;
          case 2:
            ascii[y * WIDTH + x] = '  :;';
            break;
          case 3:
            ascii[y * WIDTH + x] = '  :';
            break;
          case 4:
            ascii[y * WIDTH + x] = '  ;';
            break;
          case 5:
            ascii[y * WIDTH + x] = '  ==';
            break;
          case 6:
            ascii[y * WIDTH + x] = '  *=';
            break;
          case 7:
            ascii[y * WIDTH + x] = '  **';
            break;
          case 8:
            ascii[y * WIDTH + x] = '  =*';
            break;
          case 9:
            ascii[y * WIDTH + x] = '  .*';
            break;
          case 10:
            ascii[y * WIDTH + x] = '  *';
            break;
          case 11:
            ascii[y * WIDTH + x] = '  @';
            break;
          case 12:
            ascii[y * WIDTH + x] = '  $';
            break;
          case 13:
            ascii[y * WIDTH + x] = '  %';
            break;
          case 14:
            ascii[y * WIDTH + x] = '  #';
            break;
          case 15:
            ascii[y * WIDTH + x] = '  !';
            break;
        }
    }
  }

  // Print the ASCII art
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", ascii[y * WIDTH + x]);
    }
    printf("\n");
  }

  // Free the memory
  free(data);
  free(ascii);
}

// Main function
int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  // Convert the image to ASCII art
  image_to_ascii(argv[1]);

  return 0;
}