//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256
#define COLOR_DEPTH 8

typedef unsigned char byte;

byte palette[256][3];
byte image[WIDTH][HEIGHT];

void load_palette(char *filename) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    fprintf(stderr, "Error opening palette file: %s\n", filename);
    exit(1);
  }
  fread(palette, sizeof(palette), 1, file);
  fclose(file);
}

void load_image(char *filename) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    fprintf(stderr, "Error opening image file: %s\n", filename);
    exit(1);
  }
  fread(image, sizeof(image), 1, file);
  fclose(file);
}

void save_image(char *filename) {
  FILE *file = fopen(filename, "wb");
  if (file == NULL) {
    fprintf(stderr, "Error opening output file: %s\n", filename);
    exit(1);
  }
  fwrite(image, sizeof(image), 1, file);
  fclose(file);
}

void generate_image() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      double noise = (double)rand() / (double)RAND_MAX;
      double color = noise * 255;
      image[y][x] = color;
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <palette file> <input image> <output image>\n", argv[0]);
    exit(1);
  }

  load_palette(argv[1]);
  load_image(argv[2]);
  generate_image();
  save_image(argv[3]);

  return 0;
}