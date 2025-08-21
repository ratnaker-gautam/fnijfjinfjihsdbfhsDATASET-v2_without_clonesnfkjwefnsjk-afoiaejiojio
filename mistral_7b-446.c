//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define WIDTH 30
#define HEIGHT 10

void convertImageToAsciiArt(unsigned char image[], int width, int height) {
  char asciiArt[height][WIDTH];
  int i, j, pixelValue;

  for (i = 0; i < height; i++) {
    for (j = 0; j < width; j++) {
      pixelValue = image[i * width + j];
      if (pixelValue > 128)
        asciiArt[i][j] = '*';
      else if (pixelValue > 100)
        asciiArt[i][j] = 'o';
      else if (pixelValue > 80)
        asciiArt[i][j] = 'x';
      else if (pixelValue > 60)
        asciiArt[i][j] = '+';
      else if (pixelValue > 40)
        asciiArt[i][j] = ':';
      else
        asciiArt[i][j] = '.';
    }
    asciiArt[i][WIDTH - 1] = '\0'; // Null-terminate each row
  }

  for (i = 0; i < height; i++) {
    printf("%s\n", asciiArt[i]);
  }
}

int main(int argc, char *argv[]) {
  FILE *imageFile;
  unsigned char image[WIDTH * HEIGHT];
  int imageSize;

  if (argc != 2) {
    printf("Usage: %s <image-file>\n", argv[0]);
    return 1;
  }

  imageFile = fopen(argv[1], "rb");

  if (imageFile == NULL) {
    perror("Error opening file");
    return 1;
  }

  fread(image, 1, WIDTH * HEIGHT, imageFile);
  fclose(imageFile);

  convertImageToAsciiArt(image, WIDTH, HEIGHT);

  return 0;
}