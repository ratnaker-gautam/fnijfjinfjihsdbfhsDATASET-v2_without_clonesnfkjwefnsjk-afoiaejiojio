//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef unsigned char byte;

byte img[WIDTH * HEIGHT];
char ascii[WIDTH * HEIGHT];

void read_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  fread(img, sizeof(img), 1, fp);
  fclose(fp);
}

void convert_to_ascii() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    ascii[i] = " .,:;|#@"[img[i] / 25];
  }
}

void print_ascii() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      putchar(ascii[y * WIDTH + x]);
    }
    putchar('\n');
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image.pgm>\n", argv[0]);
    exit(1);
  }

  read_image(argv[1]);
  convert_to_ascii();
  print_ascii();

  return 0;
}