//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

unsigned char image[MAX_HEIGHT][MAX_WIDTH];

void read_image(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  fread(image, sizeof(unsigned char), MAX_WIDTH * MAX_HEIGHT, fp);
  fclose(fp);
}

void write_image(const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  fwrite(image, sizeof(unsigned char), MAX_WIDTH * MAX_HEIGHT, fp);
  fclose(fp);
}

void flip_image(void) {
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH / 2; x++) {
      unsigned char temp = image[y][x];
      image[y][x] = image[y][MAX_WIDTH - x - 1];
      image[y][MAX_WIDTH - x - 1] = temp;
    }
  }
}

void change_brightness(int brightness) {
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      int new_brightness = image[y][x] + brightness;
      if (new_brightness < 0) {
        new_brightness = 0;
      } else if (new_brightness > 255) {
        new_brightness = 255;
      }
      image[y][x] = new_brightness;
    }
  }
}

void change_contrast(int contrast) {
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      int new_contrast = image[y][x] * contrast / 100;
      if (new_contrast < 0) {
        new_contrast = 0;
      } else if (new_contrast > 255) {
        new_contrast = 255;
      }
      image[y][x] = new_contrast;
    }
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <image file>\n", argv[0]);
    exit(1);
  }

  read_image(argv[1]);

  flip_image();
  change_brightness(100);
  change_contrast(50);

  write_image("output.bmp");

  return 0;
}