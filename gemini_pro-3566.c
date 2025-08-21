//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  unsigned char *image = malloc(WIDTH * HEIGHT);
  if (image == NULL) {
    perror("Error allocating memory");
    fclose(fp);
    return 1;
  }

  fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
  fclose(fp);

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int brightness = image[y * WIDTH + x];
      char *pattern;

      if (brightness < 32) {
        pattern = "  ";
      } else if (brightness < 64) {
        pattern = ". ";
      } else if (brightness < 128) {
        pattern = ": ";
      } else if (brightness < 192) {
        pattern = "+ ";
      } else {
        pattern = "  ";
      }

      printf("%s", pattern);
    }

    printf("\n");
  }

  free(image);

  return 0;
}