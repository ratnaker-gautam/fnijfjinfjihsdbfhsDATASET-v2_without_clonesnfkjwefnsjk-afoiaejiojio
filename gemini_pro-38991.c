//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40

unsigned char image[WIDTH * HEIGHT];
char ascii[WIDTH * HEIGHT];

void read_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  fread(image, WIDTH * HEIGHT, 1, fp);
  fclose(fp);
}

void convert_to_ascii() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    int brightness = image[i];
    char c;

    if (brightness < 32) {
      c = '#';
    } else if (brightness < 64) {
      c = '&';
    } else if (brightness < 96) {
      c = 'o';
    } else if (brightness < 128) {
      c = '*';
    } else if (brightness < 160) {
      c = ':';
    } else if (brightness < 192) {
      c = ',';
    } else if (brightness < 224) {
      c = '.';
    } else {
      c = ' ';
    }

    ascii[i] = c;
  }
}

void write_ascii(const char *filename) {
  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < HEIGHT; i++) {
    fwrite(ascii + i * WIDTH, WIDTH, 1, fp);
    fwrite("\n", 1, 1, fp);
  }

  fclose(fp);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <input image> <output ASCII>", argv[0]);
    exit(EXIT_FAILURE);
  }

  read_image(argv[1]);
  convert_to_ascii();
  write_ascii(argv[2]);

  return EXIT_SUCCESS;
}