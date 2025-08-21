//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 1024
#define IMAGE_HEIGHT 768

unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];

void draw_pixel(int x, int y, unsigned char color) {
  image[x * IMAGE_WIDTH + y] = color;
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
    int steps = abs(dx) + abs(dy);
    for (int i = 0; i < steps; i++) {
      int x = x1 + i * dx / steps;
      int y = y1 + i * dy / steps;
      draw_pixel(x, y, color);
    }
  }
}

int main() {
  // Draw a red line from (0, 0) to (1024, 768)
  draw_line(0, 0, 1024, 768, 0xFF);

  // Draw a green line from (0, 768) to (1024, 0)
  draw_line(0, 768, 1024, 0, 0x00);

  // Display the image
  for (int y = 0; y < IMAGE_HEIGHT; y++) {
    for (int x = 0; x < IMAGE_WIDTH; x++) {
      printf("%c ", image[x * IMAGE_WIDTH + y]);
    }
    printf("\n");
  }

  return 0;
}