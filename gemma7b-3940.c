//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct Pixel {
  int r, g, b, a;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void drawPixel(int x, int y, Pixel pixel) {
  pixels[x + WIDTH * y] = pixel;
}

int main() {
  Pixel pixel;
  pixel.r = 255;
  pixel.g = 0;
  pixel.b = 0;
  pixel.a = 255;

  drawPixel(0, 0, pixel);
  drawPixel(1, 0, pixel);
  drawPixel(2, 0, pixel);
  drawPixel(3, 0, pixel);

  pixel.r = 0;
  pixel.g = 255;
  pixel.b = 0;
  pixel.a = 255;

  drawPixel(0, 1, pixel);
  drawPixel(1, 1, pixel);
  drawPixel(2, 1, pixel);
  drawPixel(3, 1, pixel);

  pixel.r = 0;
  pixel.g = 0;
  pixel.b = 255;
  pixel.a = 255;

  drawPixel(0, 2, pixel);
  drawPixel(1, 2, pixel);
  drawPixel(2, 2, pixel);
  drawPixel(3, 2, pixel);

  pixel.r = 255;
  pixel.g = 255;
  pixel.b = 255;
  pixel.a = 255;

  drawPixel(0, 3, pixel);
  drawPixel(1, 3, pixel);
  drawPixel(2, 3, pixel);
  drawPixel(3, 3, pixel);

  return 0;
}