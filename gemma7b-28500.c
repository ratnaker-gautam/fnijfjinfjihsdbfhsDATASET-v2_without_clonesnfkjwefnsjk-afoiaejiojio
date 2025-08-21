//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 1024
#define HEIGHT 768

#define MAX_PIXELS 768

unsigned char image[WIDTH * HEIGHT];

void draw_pixel(int x, int y, unsigned char color) {
  if (x >= WIDTH || y >= HEIGHT) {
    return;
  }
  image[x * HEIGHT + y] = color;
}

void draw_line(int x1, int y1, int x2, int y2, unsigned char color) {
  int dx = x2 - x1;
  int dy = y2 - y1;

  if (dx == 0) {
    for (int y = y1; y <= y2; y++) {
      draw_pixel(x1, y, color);
    }
  } else if (dy == 0) {
    for (int x = x1; x <= x2; x++) {
      draw_pixel(x, y1, color);
    }
  } else {
    int steep = abs(dy) > abs(dx);

    if (steep) {
      for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
          draw_pixel(x, y, color);
        }
      }
    } else {
      for (int x = x1; x <= x2; x++) {
        for (int y = y1; y <= y2; y++) {
          draw_pixel(x, y, color);
        }
      }
    }
  }
}

int main() {
  draw_pixel(100, 50, 255);
  draw_line(100, 50, 200, 100, 255);

  FILE *fp = fopen("image.bin", "wb");
  fwrite(image, WIDTH * HEIGHT, 1, fp);
  fclose(fp);

  return 0;
}