//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_WIDTH 80

typedef struct Pixel {
  int x, y;
  char color;
} Pixel;

Pixel pixels[MAX_LINES][MAX_WIDTH];

void draw_pixel(int x, int y, char color) {
  pixels[y][x].x = x;
  pixels[y][x].y = y;
  pixels[y][x].color = color;
}

void draw_line(int x1, int y1, int x2, int y2, char color) {
  draw_pixel(x1, y1, color);
  draw_pixel(x2, y2, color);
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);
  int steps = dx > dy ? dx : dy;
  for (int i = 0; i < steps; i++) {
    int x = x1 + i * (x2 - x1) / steps;
    int y = y1 + i * (y2 - y1) / steps;
    draw_pixel(x, y, color);
  }
}

void draw_circle(int x, int y, int radius, char color) {
  for (int dx = -radius; dx <= radius; dx++) {
    for (int dy = -radius; dy <= radius; dy++) {
      if (dx * dx + dy * dy <= radius * radius) {
        draw_pixel(x + dx, y + dy, color);
      }
    }
  }
}

int main() {
  int lines = 20;
  int width = 40;
  draw_circle(10, 10, 5, 'r');
  draw_line(10, 10, 30, 10, 'g');
  draw_pixel(10, 10, 'b');
  for (int y = 0; y < lines; y++) {
    for (int x = 0; x < width; x++) {
      printf("%c ", pixels[y][x].color);
    }
    printf("\n");
  }
  return 0;
}