//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct Pixel {
  int x;
  int y;
  char color;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_HEIGHT];

void drawPixel(int x, int y, char color) {
  pixels[x + MAX_WIDTH * y].x = x;
  pixels[x + MAX_WIDTH * y].y = y;
  pixels[x + MAX_WIDTH * y].color = color;
}

void drawLine(int x1, int y1, int x2, int y2, char color) {
  int dx = x2 - x1;
  int dy = y2 - y1;

  if (dx == 0) {
    for (int y = y1; y <= y2; y++) {
      drawPixel(x1, y, color);
    }
  } else if (dy == 0) {
    for (int x = x1; x <= x2; x++) {
      drawPixel(x, y1, color);
    }
  } else {
    int steep = dy > dx;
    int sign = steep ? -1 : 1;
    int y = y1 + sign;

    for (int x = x1; x <= x2; x++) {
      drawPixel(x, y, color);
      if (steep) {
        y += sign;
      }
    }
  }
}

int main() {
  drawPixel(10, 10, 'X');
  drawLine(0, 0, 50, 50, 'Y');

  for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
    printf("%c", pixels[i].color);
  }

  printf("\n");

  return 0;
}