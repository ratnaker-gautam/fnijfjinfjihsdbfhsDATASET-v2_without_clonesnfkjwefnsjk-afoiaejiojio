//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
  unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void readImage(char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }
  fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
  fclose(fp);
}

void writeImage(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }
  fwrite(image, sizeof(pixel), WIDTH * HEIGHT, fp);
  fclose(fp);
}

void flipImage(void) {
  int i, j;
  pixel temp;
  for (i = 0; i < HEIGHT / 2; i++) {
    for (j = 0; j < WIDTH; j++) {
      temp = image[i][j];
      image[i][j] = image[HEIGHT - i - 1][j];
      image[HEIGHT - i - 1][j] = temp;
    }
  }
}

void changeBrightness(int value) {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      image[i][j].r = image[i][j].r + value;
      image[i][j].g = image[i][j].g + value;
      image[i][j].b = image[i][j].b + value;
      if (image[i][j].r > 255) { image[i][j].r = 255; }
      if (image[i][j].g > 255) { image[i][j].g = 255; }
      if (image[i][j].b > 255) { image[i][j].b = 255; }
    }
  }
}

void changeContrast(float value) {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      image[i][j].r = image[i][j].r * value;
      image[i][j].g = image[i][j].g * value;
      image[i][j].b = image[i][j].b * value;
      if (image[i][j].r > 255) { image[i][j].r = 255; }
      if (image[i][j].g > 255) { image[i][j].g = 255; }
      if (image[i][j].b > 255) { image[i][j].b = 255; }
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <image_file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  readImage(argv[1]);
  flipImage();
  changeBrightness(50);
  changeContrast(1.5);
  writeImage("output.bmp");

  return EXIT_SUCCESS;
}