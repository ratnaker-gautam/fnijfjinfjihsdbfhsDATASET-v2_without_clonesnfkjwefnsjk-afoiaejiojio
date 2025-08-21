//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the pixel art canvas
#define CANVAS_WIDTH 64
#define CANVAS_HEIGHT 64
unsigned char canvas[CANVAS_WIDTH][CANVAS_HEIGHT];

// Define the pixel art colors
#define COLOR_BLACK 0
#define COLOR_WHITE 255

// Define the pixel art shapes
typedef enum {
  SHAPE_NONE,
  SHAPE_POINT,
  SHAPE_LINE,
  SHAPE_RECTANGLE,
  SHAPE_CIRCLE,
  SHAPE_ELLIPSE
} Shape;

// Define the pixel art drawing functions
void draw_point(int x, int y, unsigned char color) {
  if (x >= 0 && x < CANVAS_WIDTH && y >= 0 && y < CANVAS_HEIGHT) {
    canvas[x][y] = color;
  }
}

void draw_line(int x0, int y0, int x1, int y1, unsigned char color) {
  int dx = abs(x1 - x0);
  int dy = abs(y1 - y0);
  int sx = x0 < x1 ? 1 : -1;
  int sy = y0 < y1 ? 1 : -1;
  int err = dx - dy;

  while (x0 != x1 || y0 != y1) {
    draw_point(x0, y0, color);

    int e2 = 2 * err;
    if (e2 > -dy) {
      err -= dy;
      x0 += sx;
    }
    if (e2 < dx) {
      err += dx;
      y0 += sy;
    }
  }
}

void draw_rectangle(int x0, int y0, int x1, int y1, unsigned char color) {
  draw_line(x0, y0, x1, y0, color);
  draw_line(x1, y0, x1, y1, color);
  draw_line(x1, y1, x0, y1, color);
  draw_line(x0, y1, x0, y0, color);
}

void draw_circle(int x0, int y0, int radius, unsigned char color) {
  int x = 0;
  int y = radius;
  int err = 0;

  while (x <= y) {
    draw_point(x0 + x, y0 + y, color);
    draw_point(x0 + y, y0 + x, color);
    draw_point(x0 - x, y0 + y, color);
    draw_point(x0 - y, y0 + x, color);
    draw_point(x0 + x, y0 - y, color);
    draw_point(x0 + y, y0 - x, color);
    draw_point(x0 - x, y0 - y, color);
    draw_point(x0 - y, y0 - x, color);

    int e2 = 2 * err + 2 * x - 1;
    if (e2 >= 0) {
      err += x;
      x++;
      y--;
    } else {
      err += x + y - 1;
      x++;
    }
  }
}

void draw_ellipse(int x0, int y0, int rx, int ry, unsigned char color) {
  int x = 0;
  int y = ry;
  int err = 0;

  while (x <= y) {
    draw_point(x0 + x, y0 + y, color);
    draw_point(x0 + y, y0 + x, color);
    draw_point(x0 - x, y0 + y, color);
    draw_point(x0 - y, y0 + x, color);
    draw_point(x0 + x, y0 - y, color);
    draw_point(x0 + y, y0 - x, color);
    draw_point(x0 - x, y0 - y, color);
    draw_point(x0 - y, y0 - x, color);

    int e2 = 2 * err + 2 * x - 1;
    if (e2 >= 0) {
      err += x;
      x++;
      y--;
    } else {
      err += x + y - 1;
      x++;
    }
  }
}

// Define the pixel art rendering function
void render_canvas() {
  for (int y = 0; y < CANVAS_HEIGHT; y++) {
    for (int x = 0; x < CANVAS_WIDTH; x++) {
      putchar(canvas[x][y]);
    }
    putchar('\n');
  }
}

// Define the main function
int main() {
  // Clear the canvas
  for (int y = 0; y < CANVAS_HEIGHT; y++) {
    for (int x = 0; x < CANVAS_WIDTH; x++) {
      canvas[x][y] = COLOR_BLACK;
    }
  }

  // Draw a pixel art masterpiece
  draw_circle(CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2, CANVAS_WIDTH / 4, COLOR_WHITE);

  // Render the canvas
  render_canvas();

  return 0;
}