//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", argv[1]);
    return 1;
  }

  unsigned char header[14];
  fread(header, sizeof(header), 1, fp);

  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Error: not a BMP file\n");
    fclose(fp);
    return 1;
  }

  int width = *(int *)&header[18];
  int height = *(int *)&header[22];

  if (width > MAX_WIDTH || height > MAX_HEIGHT) {
    fprintf(stderr, "Error: image too large\n");
    fclose(fp);
    return 1;
  }

  unsigned char *data = malloc(width * height * 3);
  fread(data, width * height * 3, 1, fp);
  fclose(fp);

  double r, g, b, gray;
  char *ascii = malloc(width * height + 1);
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      r = data[(y * width + x) * 3 + 2];
      g = data[(y * width + x) * 3 + 1];
      b = data[(y * width + x) * 3 + 0];

      gray = (r + g + b) / 3.0;

      ascii[y * width + x] = " .:-=+*#%@";
      int index = (int)(gray / 255.0 * 10.0);
      ascii[y * width + x] = ascii[index];
    }
    ascii[y * width + width] = '\n';
  }
  ascii[width * height] = '\0';

  printf("%s", ascii);
  free(ascii);
  free(data);

  return 0;
}