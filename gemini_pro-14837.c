//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
  // Read the input image
  FILE *f = fopen("input.bmp", "rb");
  if (f == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Check the file type
  char header[2];
  fread(header, 1, 2, f);
  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: Not a valid BMP file\n");
    fclose(f);
    return EXIT_FAILURE;
  }

  // Read the file size
  int filesize;
  fread(&filesize, 4, 1, f);

  // Read the offset to the image data
  int offset;
  fread(&offset, 4, 1, f);

  // Read the width and height of the image
  int width;
  int height;
  fread(&width, 4, 1, f);
  fread(&height, 4, 1, f);

  // Check the image dimensions
  if (width != WIDTH || height != HEIGHT) {
    fprintf(stderr, "Error: Image dimensions do not match\n");
    fclose(f);
    return EXIT_FAILURE;
  }

  // Read the image data
  unsigned char data[WIDTH * HEIGHT * 3];
  fread(data, 1, WIDTH * HEIGHT * 3, f);

  // Convert the image data to ASCII art
  char art[WIDTH * HEIGHT + 1];
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    float brightness = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3.0f;
    char c;
    if (brightness < 32) {
      c = '#';
    } else if (brightness < 64) {
      c = '%';
    } else if (brightness < 96) {
      c = '-';
    } else if (brightness < 128) {
      c = '=';
    } else if (brightness < 160) {
      c = '+';
    } else if (brightness < 192) {
      c = '*';
    } else if (brightness < 224) {
      c = ',';
    } else {
      c = ' ';
    }
    art[i] = c;
  }

  // Print the ASCII art
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", art[i * WIDTH + j]);
    }
    printf("\n");
  }

  // Close the file
  fclose(f);

  return EXIT_SUCCESS;
}