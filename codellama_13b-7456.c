//Code Llama-13B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_VALUE 255

typedef struct {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} Pixel;

void flip_image(Pixel image[WIDTH][HEIGHT]) {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT / 2; j++) {
      Pixel temp = image[i][j];
      image[i][j] = image[i][HEIGHT - j - 1];
      image[i][HEIGHT - j - 1] = temp;
    }
  }
}

void adjust_brightness(Pixel image[WIDTH][HEIGHT], int brightness) {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      image[i][j].r += brightness;
      image[i][j].g += brightness;
      image[i][j].b += brightness;
      if (image[i][j].r > MAX_VALUE) image[i][j].r = MAX_VALUE;
      if (image[i][j].g > MAX_VALUE) image[i][j].g = MAX_VALUE;
      if (image[i][j].b > MAX_VALUE) image[i][j].b = MAX_VALUE;
    }
  }
}

void adjust_contrast(Pixel image[WIDTH][HEIGHT], float contrast) {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      image[i][j].r = (image[i][j].r - 127.5) * contrast + 127.5;
      image[i][j].g = (image[i][j].g - 127.5) * contrast + 127.5;
      image[i][j].b = (image[i][j].b - 127.5) * contrast + 127.5;
      if (image[i][j].r < 0) image[i][j].r = 0;
      if (image[i][j].g < 0) image[i][j].g = 0;
      if (image[i][j].b < 0) image[i][j].b = 0;
      if (image[i][j].r > MAX_VALUE) image[i][j].r = MAX_VALUE;
      if (image[i][j].g > MAX_VALUE) image[i][j].g = MAX_VALUE;
      if (image[i][j].b > MAX_VALUE) image[i][j].b = MAX_VALUE;
    }
  }
}

int main() {
  Pixel image[WIDTH][HEIGHT];
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      image[i][j].r = i;
      image[i][j].g = j;
      image[i][j].b = i * j;
    }
  }
  flip_image(image);
  adjust_brightness(image, 50);
  adjust_contrast(image, 1.5);
  return 0;
}