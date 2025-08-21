//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

unsigned char image[WIDTH * HEIGHT];

void read_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  fread(image, sizeof(image), 1, fp);
  fclose(fp);
}

void convert_to_ascii() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    unsigned char c = image[i];
    if (c < 32) {
      image[i] = ' ';
    } else if (c < 64) {
      image[i] = '.';
    } else if (c < 96) {
      image[i] = ':';
    } else if (c < 128) {
      image[i] = '=';
    } else if (c < 160) {
      image[i] = '*';
    } else if (c < 192) {
      image[i] = '#';
    } else {
      image[i] = '@';
    }
  }
}

void print_ascii() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", image[i * WIDTH + j]);
    }
    printf("\n");
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    exit(1);
  }

  read_image(argv[1]);
  convert_to_ascii();
  print_ascii();

  return 0;
}