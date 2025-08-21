//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 8
#define HEIGHT 8

typedef struct Pixel {
  int x;
  int y;
  int r;
  int g;
  int b;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void drawPixel(int x, int y, int r, int g, int b) {
  pixels[x * HEIGHT + y].r = r;
  pixels[x * HEIGHT + y].g = g;
  pixels[x * HEIGHT + y].b = b;
}

void drawLine(int x1, int y1, int x2, int y2, int r, int g, int b) {
  int dx = x2 - x1;
  int dy = y2 - y1;

  if (dx == 0) {
    for (int y = y1; y <= y2; y++) {
      drawLine(x1, y, x1, y, r, g, b);
    }
  } else if (dy == 0) {
    for (int x = x1; x <= x2; x++) {
      drawLine(x, y1, x, y1, r, g, b);
    }
  } else {
    int sign = dx > 0 ? 1 : -1;
    int i = abs(dx) - 1;

    for (int x = x1; x <= x2; x++) {
      int y = y1 + (i * sign) / abs(dx);
      drawLine(x, y, x, y, r, g, b);
      i += sign;
    }
  }
}

int main() {
  drawPixel(0, 0, 255, 0, 0);
  drawPixel(1, 0, 0, 255, 0);
  drawLine(0, 0, 4, 4, 255, 0, 0);

  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    printf("%d, %d, %d, %d, %d\n", pixels[i].x, pixels[i].y, pixels[i].r, pixels[i].g, pixels[i].b);
  }

  return 0;
}