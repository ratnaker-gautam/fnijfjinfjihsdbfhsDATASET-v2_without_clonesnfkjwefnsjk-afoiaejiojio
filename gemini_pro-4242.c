//GEMINI-pro DATASET v1.0 Category: Educational ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define the canvas size
#define CANVAS_WIDTH  80
#define CANVAS_HEIGHT 25

// Define the colors
#define BLACK   0
#define WHITE  255

// Define the brush sizes
#define BRUSH_SIZE_SMALL  3
#define BRUSH_SIZE_MEDIUM 5
#define BRUSH_SIZE_LARGE  7

// Create the canvas
unsigned char canvas[CANVAS_WIDTH * CANVAS_HEIGHT];

// Create the brush
unsigned char brush[BRUSH_SIZE_SMALL * BRUSH_SIZE_SMALL];

// Initialize the canvas to white
void init_canvas() {
  for (int i = 0; i < CANVAS_WIDTH * CANVAS_HEIGHT; i++) {
    canvas[i] = WHITE;
  }
}

// Initialize the brush to black
void init_brush() {
  for (int i = 0; i < BRUSH_SIZE_SMALL * BRUSH_SIZE_SMALL; i++) {
    brush[i] = BLACK;
  }
}

// Draw a pixel on the canvas
void draw_pixel(int x, int y, unsigned char color) {
  if (x >= 0 && x < CANVAS_WIDTH && y >= 0 && y < CANVAS_HEIGHT) {
    canvas[x + y * CANVAS_WIDTH] = color;
  }
}

// Draw a line on the canvas
void draw_line(int x1, int y1, int x2, int y2, unsigned char color) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
  float x_increment = dx / (float) steps;
  float y_increment = dy / (float) steps;
  float x = x1;
  float y = y1;
  for (int i = 0; i < steps; i++) {
    draw_pixel(round(x), round(y), color);
    x += x_increment;
    y += y_increment;
  }
}

// Draw a circle on the canvas
void draw_circle(int x, int y, int radius, unsigned char color) {
  for (int i = -radius; i <= radius; i++) {
    for (int j = -radius; j <= radius; j++) {
      if (i * i + j * j <= radius * radius) {
        draw_pixel(x + i, y + j, color);
      }
    }
  }
}

// Draw a rectangle on the canvas
void draw_rectangle(int x, int y, int width, int height, unsigned char color) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      draw_pixel(x + i, y + j, color);
    }
  }
}

// Draw a triangle on the canvas
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3, unsigned char color) {
  draw_line(x1, y1, x2, y2, color);
  draw_line(x2, y2, x3, y3, color);
  draw_line(x3, y3, x1, y1, color);
}

// Draw a star on the canvas
void draw_star(int x, int y, int radius, unsigned char color) {
  draw_line(x, y - radius, x, y + radius, color);
  draw_line(x - radius, y, x + radius, y, color);
  draw_line(x - radius, y - radius, x + radius, y + radius, color);
  draw_line(x - radius, y + radius, x + radius, y - radius, color);
}

// Draw an image on the canvas
void draw_image(unsigned char *image, int width, int height, int x, int y) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      draw_pixel(x + i, y + j, image[i + j * width]);
    }
  }
}

// Save the canvas to a file
void save_canvas(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    printf("Error: could not open file %s\n", filename);
    return;
  }
  fwrite(canvas, CANVAS_WIDTH * CANVAS_HEIGHT, 1, fp);
  fclose(fp);
}

// Main function
int main() {
  // Initialize the canvas and brush
  init_canvas();
  init_brush();

  // Draw a scene on the canvas
  draw_rectangle(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, WHITE);
  draw_circle(CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2, 50, BLACK);
  draw_line(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, BLACK);
  draw_line(CANVAS_WIDTH, 0, 0, CANVAS_HEIGHT, BLACK);
  draw_triangle(CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2, CANVAS_WIDTH / 2 + 50, CANVAS_HEIGHT / 2, CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2 + 50, BLACK);
  draw_star(CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2, 25, BLACK);

  // Save the canvas to a file
  save_canvas("canvas.bmp");

  return 0;
}