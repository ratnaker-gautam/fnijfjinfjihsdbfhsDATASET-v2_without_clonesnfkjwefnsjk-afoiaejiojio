//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24

typedef unsigned char byte;

byte image[MAX_HEIGHT][MAX_WIDTH];
char ascii[MAX_HEIGHT][MAX_WIDTH];

void load_image(char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("fopen");
    exit(1);
  }

  fread(image, sizeof(image), 1, fp);
  fclose(fp);
}

void convert_to_ascii() {
  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      int brightness = image[i][j];
      char c;

      if (brightness <= 31) {
        c = ' ';
      } else if (brightness <= 63) {
        c = '.';
      } else if (brightness <= 95) {
        c = ',';
      } else if (brightness <= 127) {
        c = ':';
      } else if (brightness <= 159) {
        c = '=';
      } else if (brightness <= 191) {
        c = '*';
      } else if (brightness <= 223) {
        c = '#';
      } else {
        c = '@';
      }

      ascii[i][j] = c;
    }
  }
}

void print_ascii() {
  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      printf("%c", ascii[i][j]);
    }
    printf("\n");
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
    exit(1);
  }

  load_image(argv[1]);
  convert_to_ascii();
  print_ascii();

  return 0;
}