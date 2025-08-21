//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the width and height of the canvas
#define WIDTH 100
#define HEIGHT 100

// Define the colors
#define BLACK 0
#define WHITE 255
#define GRAY 128

// Define the brush sizes
#define SMALL_BRUSH 1
#define MEDIUM_BRUSH 2
#define LARGE_BRUSH 3

// Define the brush shapes
#define SQUARE 0
#define CIRCLE 1

// Create a canvas
unsigned char canvas[WIDTH][HEIGHT];

// Create a brush
int brush_size = SMALL_BRUSH;
int brush_shape = SQUARE;

// Initialize the canvas
void init_canvas() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      canvas[i][j] = BLACK;
    }
  }
}

// Set the brush size
void set_brush_size(int size) {
  brush_size = size;
}

// Set the brush shape
void set_brush_shape(int shape) {
  brush_shape = shape;
}

// Draw a pixel
void draw_pixel(int x, int y, unsigned char color) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
    canvas[x][y] = color;
  }
}

// Draw a line
void draw_line(int x0, int y0, int x1, int y1, unsigned char color) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = (dx > dy ? dx : -dy) / 2;
  while (x0 != x1 || y0 != y1) {
    draw_pixel(x0, y0, color);
    int e2 = err;
    if (e2 > -dx) {
      err -= dy;
      x0 += sx;
    }
    if (e2 < dy) {
      err += dx;
      y0 += sy;
    }
  }
}

// Draw a rectangle
void draw_rectangle(int x, int y, int width, int height, unsigned char color) {
  for (int i = 0; i < width; i++) {
    draw_line(x + i, y, x + i, y + height, color);
  }
  for (int i = 0; i < height; i++) {
    draw_line(x, y + i, x + width, y + i, color);
  }
}

// Draw a circle
void draw_circle(int x, int y, int radius, unsigned char color) {
  int f = 1 - radius;
  int ddF_x = 1;
  int ddF_y = -2 * radius;
  int x0 = 0;
  int y0 = radius;

  draw_pixel(x, y + radius, color);
  draw_pixel(x, y - radius, color);
  draw_pixel(x + radius, y, color);
  draw_pixel(x - radius, y, color);

  while (x0 < y0) {
    if (f >= 0) {
      y0--;
      ddF_y += 2;
      f += ddF_y;
    }
    x0++;
    ddF_x += 2;
    f += ddF_x;

    draw_pixel(x + x0, y + y0, color);
    draw_pixel(x - x0, y + y0, color);
    draw_pixel(x + x0, y - y0, color);
    draw_pixel(x - x0, y - y0, color);
    draw_pixel(x + y0, y + x0, color);
    draw_pixel(x - y0, y + x0, color);
    draw_pixel(x + y0, y - x0, color);
    draw_pixel(x - y0, y - x0, color);
  }
}

// Generate a random color
unsigned char random_color() {
  return (unsigned char)(rand() % 256);
}

// Generate a random point
void random_point(int *x, int *y) {
  *x = rand() % WIDTH;
  *y = rand() % HEIGHT;
}

// Generate a random brush size
int random_brush_size() {
  return rand() % 3 + 1;
}

// Generate a random brush shape
int random_brush_shape() {
  return rand() % 2;
}

// Generate a random pixel art
void generate_pixel_art() {
  // Set the background color
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      canvas[i][j] = GRAY;
    }
  }

  // Generate random shapes
  for (int i = 0; i < 100; i++) {
    // Set the brush size
    set_brush_size(random_brush_size());

    // Set the brush shape
    set_brush_shape(random_brush_shape());

    // Generate a random point
    int x, y;
    random_point(&x, &y);

    // Draw a shape
    switch (brush_shape) {
      case SQUARE:
        draw_rectangle(x, y, brush_size, brush_size, random_color());
        break;
      case CIRCLE:
        draw_circle(x, y, brush_size, random_color());
        break;
    }
  }
}

// Save the pixel art to a file
void save_pixel_art(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    printf("Error opening file %s", filename);
    return;
  }

  // Write the header
  fprintf(fp, "P5\n%d %d\n255\n", WIDTH, HEIGHT);

  // Write the pixels
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      fwrite(&canvas[i][j], 1, 1, fp);
    }
  }

  fclose(fp);
}

int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the canvas
  init_canvas();

  // Generate the pixel art
  generate_pixel_art();

  // Save the pixel art to a file
  save_pixel_art("pixel_art.pgm");

  return 0;
}