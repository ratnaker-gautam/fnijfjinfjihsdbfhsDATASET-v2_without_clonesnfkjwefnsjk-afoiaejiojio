//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
  // Open the image file.
  FILE *image = fopen("image.jpg", "rb");
  if (image == NULL) {
    perror("Error opening image file");
    return EXIT_FAILURE;
  }

  // Read the image data into a buffer.
  unsigned char *data = malloc(WIDTH * HEIGHT * 3);
  if (data == NULL) {
    perror("Error allocating memory for image data");
    fclose(image);
    return EXIT_FAILURE;
  }
  fread(data, 1, WIDTH * HEIGHT * 3, image);
  fclose(image);

  // Convert the image data to ASCII art.
  char *ascii = malloc(WIDTH * HEIGHT);
  if (ascii == NULL) {
    perror("Error allocating memory for ASCII art");
    free(data);
    return EXIT_FAILURE;
  }
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Calculate the average intensity of the pixel.
      int r = data[(y * WIDTH + x) * 3];
      int g = data[(y * WIDTH + x) * 3 + 1];
      int b = data[(y * WIDTH + x) * 3 + 2];
      int intensity = (r + g + b) / 3;

      // Convert the intensity to an ASCII character.
      char c;
      if (intensity < 32) {
        c = ' ';
      } else if (intensity < 64) {
        c = '.';
      } else if (intensity < 96) {
        c = ',';
      } else if (intensity < 128) {
        c = ':';
      } else if (intensity < 160) {
        c = '*';
      } else if (intensity < 192) {
        c = '=';
      } else if (intensity < 224) {
        c = '#';
      } else {
        c = '@';
      }

      // Store the ASCII character in the buffer.
      ascii[y * WIDTH + x] = c;
    }
  }

  // Print the ASCII art to the console.
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", ascii[y * WIDTH + x]);
    }
    printf("\n");
  }

  // Free the memory allocated for the image data and the ASCII art.
  free(data);
  free(ascii);

  return EXIT_SUCCESS;
}