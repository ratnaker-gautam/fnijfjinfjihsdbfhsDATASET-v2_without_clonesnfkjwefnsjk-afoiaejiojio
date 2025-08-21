//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

unsigned char image[WIDTH][HEIGHT];

void read_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("fopen");
    exit(1);
  }

  fread(image, sizeof(image), 1, fp);
  fclose(fp);
}

void write_ascii_art(const char *filename) {
  FILE *fp = fopen(filename, "w");
  if (!fp) {
    perror("fopen");
    exit(1);
  }

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      unsigned char pixel = image[i][j];
      double brightness = pixel / 255.0;

      char *chars = " .:-=+*#%@";
      int index = (int)(brightness * strlen(chars));

      fprintf(fp, "%c", chars[index]);
    }

    fprintf(fp, "\n");
  }

  fclose(fp);
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <input_image> <output_ascii_art>\n", argv[0]);
    exit(1);
  }

  read_image(argv[1]);
  write_ascii_art(argv[2]);

  return 0;
}