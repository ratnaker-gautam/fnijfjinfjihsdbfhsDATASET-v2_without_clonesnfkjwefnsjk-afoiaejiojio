//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct Pixel {
  int r, g, b, a;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void draw_pixel(int x, int y, Pixel pixel) {
  pixels[x + WIDTH * y] = pixel;
}

void generate_pixel_art() {
  Pixel pixel;

  pixel.r = 255;
  pixel.g = 0;
  pixel.b = 0;
  pixel.a = 255;

  draw_pixel(0, 0, pixel);
  draw_pixel(1, 0, pixel);
  draw_pixel(2, 0, pixel);

  pixel.r = 0;
  pixel.g = 255;
  pixel.b = 0;
  pixel.a = 255;

  draw_pixel(0, 1, pixel);
  draw_pixel(1, 1, pixel);
  draw_pixel(2, 1, pixel);

  pixel.r = 0;
  pixel.g = 0;
  pixel.b = 255;
  pixel.a = 255;

  draw_pixel(0, 2, pixel);
  draw_pixel(1, 2, pixel);
  draw_pixel(2, 2, pixel);
}

int main() {
  generate_pixel_art();

  return 0;
}