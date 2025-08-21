//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 100
#define HEIGHT 100

typedef unsigned char pixel_t;

pixel_t pixel(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return 0;
  }
  return 255;
}

void plot(pixel_t *pixels, int width, int height, int x, int y, pixel_t color) {
  if (x < 0 || x >= width || y < 0 || y >= height) {
    return;
  }
  pixels[y * width + x] = color;
}

void draw_line(pixel_t *pixels, int width, int height, int x0, int y0, int x1, int y1, pixel_t color) {
  int dx = x1 - x0;
  int dy = y1 - y0;
  int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
  float x_inc = dx / (float)steps;
  float y_inc = dy / (float)steps;
  float x = x0;
  float y = y0;
  for (int i = 0; i <= steps; i++) {
    plot(pixels, width, height, round(x), round(y), color);
    x += x_inc;
    y += y_inc;
  }
}

void draw_circle(pixel_t *pixels, int width, int height, int xc, int yc, int radius, pixel_t color) {
  int x = 0;
  int y = radius;
  int p = 3 - 2 * radius;
  while (y >= 0) {
    plot(pixels, width, height, xc + x, yc + y, color);
    plot(pixels, width, height, xc - x, yc + y, color);
    plot(pixels, width, height, xc + x, yc - y, color);
    plot(pixels, width, height, xc - x, yc - y, color);
    if (p < 0) {
      p += 4 * x + 6;
    } else {
      p += 4 * (x - y) + 10;
      y--;
    }
    x++;
  }
}

void draw_rectangle(pixel_t *pixels, int width, int height, int x0, int y0, int x1, int y1, pixel_t color) {
  draw_line(pixels, width, height, x0, y0, x1, y0, color);
  draw_line(pixels, width, height, x1, y0, x1, y1, color);
  draw_line(pixels, width, height, x1, y1, x0, y1, color);
  draw_line(pixels, width, height, x0, y1, x0, y0, color);
}

void draw_triangle(pixel_t *pixels, int width, int height, int x0, int y0, int x1, int y1, int x2, int y2, pixel_t color) {
  draw_line(pixels, width, height, x0, y0, x1, y1, color);
  draw_line(pixels, width, height, x1, y1, x2, y2, color);
  draw_line(pixels, width, height, x2, y2, x0, y0, color);
}

void draw_pixel_art(pixel_t *pixels, int width, int height) {
  // Background
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      plot(pixels, width, height, x, y, 255);
    }
  }

  // Rectangle
  draw_rectangle(pixels, width, height, 20, 20, 80, 80, 0);

  // Circle
  draw_circle(pixels, width, height, 50, 50, 25, 0);

  // Line
  draw_line(pixels, width, height, 10, 10, 90, 90, 0);

  // Triangle
  draw_triangle(pixels, width, height, 20, 90, 80, 90, 50, 60, 0);
}

int main() {
  pixel_t pixels[WIDTH * HEIGHT];
  draw_pixel_art(pixels, WIDTH, HEIGHT);

  // Write the pixel art to a file
  FILE *file = fopen("pixel_art.ppm", "wb");
  fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(pixels, sizeof(pixel_t), WIDTH * HEIGHT, file);
  fclose(file);

  return 0;
}