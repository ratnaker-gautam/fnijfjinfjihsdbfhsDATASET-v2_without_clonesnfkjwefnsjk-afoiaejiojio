//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef struct {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} pixel;

pixel image[MAX_HEIGHT][MAX_WIDTH];

void read_image(char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Read the header information
  int width, height;
  fread(&width, sizeof(int), 1, fp);
  fread(&height, sizeof(int), 1, fp);

  // Read the pixel data
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      fread(&image[i][j].r, sizeof(unsigned char), 1, fp);
      fread(&image[i][j].g, sizeof(unsigned char), 1, fp);
      fread(&image[i][j].b, sizeof(unsigned char), 1, fp);
    }
  }

  fclose(fp);
}

void write_image(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Write the header information
  int width, height;
  width = MAX_WIDTH;
  height = MAX_HEIGHT;
  fwrite(&width, sizeof(int), 1, fp);
  fwrite(&height, sizeof(int), 1, fp);

  // Write the pixel data
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      fwrite(&image[i][j].r, sizeof(unsigned char), 1, fp);
      fwrite(&image[i][j].g, sizeof(unsigned char), 1, fp);
      fwrite(&image[i][j].b, sizeof(unsigned char), 1, fp);
    }
  }

  fclose(fp);
}

void flip_image_horizontally() {
  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH / 2; j++) {
      pixel temp = image[i][j];
      image[i][j] = image[i][MAX_WIDTH - j - 1];
      image[i][MAX_WIDTH - j - 1] = temp;
    }
  }
}

void flip_image_vertically() {
  for (int i = 0; i < MAX_HEIGHT / 2; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      pixel temp = image[i][j];
      image[i][j] = image[MAX_HEIGHT - i - 1][j];
      image[MAX_HEIGHT - i - 1][j] = temp;
    }
  }
}

void change_brightness(int brightness) {
  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      image[i][j].r += brightness;
      image[i][j].g += brightness;
      image[i][j].b += brightness;
    }
  }
}

void change_contrast(int contrast) {
  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      image[i][j].r = (image[i][j].r - 128) * contrast + 128;
      image[i][j].g = (image[i][j].g - 128) * contrast + 128;
      image[i][j].b = (image[i][j].b - 128) * contrast + 128;
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <input_image> <output_image>\n", argv[0]);
    exit(1);
  }

  read_image(argv[1]);

  flip_image_horizontally();
  flip_image_vertically();
  change_brightness(50);
  change_contrast(150);

  write_image(argv[2]);

  return 0;
}