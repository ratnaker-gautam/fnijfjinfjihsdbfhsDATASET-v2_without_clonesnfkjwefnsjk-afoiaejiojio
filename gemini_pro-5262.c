//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

// Paranoid Pixel Art Generator

// Define the canvas size
#define WIDTH 1024
#define HEIGHT 768

// Define the color palette
#define BLACK 0
#define WHITE 255

// Define the brush size
#define BRUSH_SIZE 5

// Define the brush shape
#define BRUSH_SHAPE_CIRCLE 0
#define BRUSH_SHAPE_SQUARE 1

// Define the brush mode
#define BRUSH_MODE_NORMAL 0
#define BRUSH_MODE_ERASER 1

// Define the canvas
unsigned char canvas[WIDTH * HEIGHT];

// Define the brush
unsigned char brush[BRUSH_SIZE * BRUSH_SIZE];

// Define the brush position
int brush_x;
int brush_y;

// Define the brush shape
int brush_shape;

// Define the brush mode
int brush_mode;

// Initialize the canvas
void init_canvas() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    canvas[i] = WHITE;
  }
}

// Initialize the brush
void init_brush() {
  for (int i = 0; i < BRUSH_SIZE * BRUSH_SIZE; i++) {
    brush[i] = BLACK;
  }
}

// Set the brush position
void set_brush_position(int x, int y) {
  brush_x = x;
  brush_y = y;
}

// Set the brush shape
void set_brush_shape(int shape) {
  brush_shape = shape;
}

// Set the brush mode
void set_brush_mode(int mode) {
  brush_mode = mode;
}

// Draw a pixel at the specified position
void draw_pixel(int x, int y, unsigned char color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  canvas[x + y * WIDTH] = color;
}

// Draw a line from the specified start position to the specified end position
void draw_line(int x0, int y0, int x1, int y1, unsigned char color) {
  int dx = abs(x1 - x0);
  int dy = abs(y1 - y0);

  int sx = x0 < x1 ? 1 : -1;
  int sy = y0 < y1 ? 1 : -1;

  int err = dx - dy;

  while (x0 != x1 || y0 != y1) {
    draw_pixel(x0, y0, color);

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

// Draw a circle at the specified position with the specified radius
void draw_circle(int x0, int y0, int radius, unsigned char color) {
  int x = radius - 1;
  int y = 0;
  int dx = 1;
  int dy = 1;
  int err = dx - (radius << 1);

  while (x >= y) {
    draw_pixel(x0 + x, y0 + y, color);
    draw_pixel(x0 + y, y0 + x, color);
    draw_pixel(x0 - x, y0 + y, color);
    draw_pixel(x0 - y, y0 + x, color);
    draw_pixel(x0 - x, y0 - y, color);
    draw_pixel(x0 - y, y0 - x, color);
    draw_pixel(x0 + x, y0 - y, color);
    draw_pixel(x0 + y, y0 - x, color);

    if (err <= 0) {
      y++;
      err += dy;
      dy += 2;
    }

    if (err > 0) {
      x--;
      dx += 2;
      err += -dx + dy;
    }
  }
}

// Draw a rectangle at the specified position with the specified width and height
void draw_rectangle(int x0, int y0, int width, int height, unsigned char color) {
  for (int i = 0; i < width; i++) {
    draw_pixel(x0 + i, y0, color);
    draw_pixel(x0 + i, y0 + height - 1, color);
  }

  for (int i = 0; i < height; i++) {
    draw_pixel(x0, y0 + i, color);
    draw_pixel(x0 + width - 1, y0 + i, color);
  }
}

// Draw an image at the specified position
void draw_image(int x0, int y0, const unsigned char *image, int width, int height) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      draw_pixel(x0 + i, y0 + j, image[i + j * width]);
    }
  }
}

// Save the canvas to a file
void save_canvas(const char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    return;
  }

  fwrite(canvas, WIDTH * HEIGHT, 1, fp);
  fclose(fp);
}

// Main function
int main(int argc, char **argv) {
  // Initialize the canvas
  init_canvas();

  // Initialize the brush
  init_brush();

  // Set the brush position
  set_brush_position(0, 0);

  // Set the brush shape
  set_brush_shape(BRUSH_SHAPE_CIRCLE);

  // Set the brush mode
  set_brush_mode(BRUSH_MODE_NORMAL);

  // Draw a circle
  draw_circle(100, 100, 50, BLACK);

  // Draw a rectangle
  draw_rectangle(200, 200, 100, 50, BLACK);

  // Draw an image
  const unsigned char image[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  };

  draw_image(300, 300, image, 5, 5);

  // Save the canvas to a file
  save_canvas("output.bmp");

  return 0;
}