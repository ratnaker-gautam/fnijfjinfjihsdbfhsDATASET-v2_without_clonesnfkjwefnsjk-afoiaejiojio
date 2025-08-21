//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH  256
#define MAX_HEIGHT 256

typedef struct {
  unsigned char r, g, b;
} pixel;

typedef struct {
  int width, height;
  pixel data[MAX_HEIGHT][MAX_WIDTH];
} image;

void read_image(image *img, char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    fprintf(stderr, "Error opening file: %s\n", filename);
    exit(1);
  }

  fscanf(fp, "P3\n%d %d\n255\n", &img->width, &img->height);

  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      fscanf(fp, "%hhu %hhu %hhu\n", &img->data[y][x].r, &img->data[y][x].g, &img->data[y][x].b);
    }
  }

  fclose(fp);
}

void write_image(image *img, char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    fprintf(stderr, "Error opening file: %s\n", filename);
    exit(1);
  }

  fprintf(fp, "P3\n%d %d\n255\n", img->width, img->height);

  for (int y = 0; y < img->height; y++) {
    for (int x = 0; x < img->width; x++) {
      fprintf(fp, "%hhu %hhu %hhu\n", img->data[y][x].r, img->data[y][x].g, img->data[y][x].b);
    }
  }

  fclose(fp);
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
    exit(1);
  }

  image img;
  read_image(&img, argv[1]);

  unsigned char *ascii_data = malloc(img.width * img.height);
  if (!ascii_data) {
    fprintf(stderr, "Error allocating memory\n");
    exit(1);
  }

  for (int y = 0; y < img.height; y++) {
    for (int x = 0; x < img.width; x++) {
      ascii_data[y * img.width + x] = (img.data[y][x].r + img.data[y][x].g + img.data[y][x].b) / 3;
    }
  }

  FILE *fp = fopen(argv[2], "wb");
  if (!fp) {
    fprintf(stderr, "Error opening file: %s\n", argv[2]);
    exit(1);
  }

  for (int y = 0; y < img.height; y++) {
    for (int x = 0; x < img.width; x++) {
      fputc(" .:-=+*#%@"[ascii_data[y * img.width + x] / 25], fp);
    }
    fputc('\n', fp);
  }

  fclose(fp);

  return 0;
}