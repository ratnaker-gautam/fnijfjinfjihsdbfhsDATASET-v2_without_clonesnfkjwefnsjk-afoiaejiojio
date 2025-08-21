//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 100
#define MAX_HEIGHT 100

// Define the colors that can be used in the image
#define COLOR_BLACK 0
#define COLOR_WHITE 1

// Create a 2D array to represent the image
int image[MAX_WIDTH][MAX_HEIGHT];

// Function to initialize the image to all white
void init_image() {
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      image[i][j] = COLOR_WHITE;
    }
  }
}

// Function to set a pixel to a specific color
void set_pixel(int x, int y, int color) {
  if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT) {
    image[x][y] = color;
  }
}

// Function to draw a line from one point to another
void draw_line(int x1, int y1, int x2, int y2, int color) {
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);
  int sx = (x2 - x1) / dx;
  int sy = (y2 - y1) / dy;
  int err = dx - dy;

  while (x1 != x2 || y1 != y2) {
    set_pixel(x1, y1, color);
    int e2 = 2 * err;
    if (e2 > -dy) {
      err -= dy;
      x1 += sx;
    }
    if (e2 < dx) {
      err += dx;
      y1 += sy;
    }
  }
}

// Function to draw a circle with a given radius and center
void draw_circle(int x0, int y0, int radius, int color) {
  int x = radius;
  int y = 0;
  int err = 0;

  while (x >= y) {
    set_pixel(x0 + x, y0 + y, color);
    set_pixel(x0 - x, y0 + y, color);
    set_pixel(x0 + x, y0 - y, color);
    set_pixel(x0 - x, y0 - y, color);
    set_pixel(x0 + y, y0 + x, color);
    set_pixel(x0 - y, y0 + x, color);
    set_pixel(x0 + y, y0 - x, color);
    set_pixel(x0 - y, y0 - x, color);

    y++;
    err += 1 + 2 * y;
    if (2 * (err - x) + 1 > 0) {
      x--;
      err -= 1 + 2 * x;
    }
  }
}

// Function to draw a rectangle with given width and height
void draw_rectangle(int x, int y, int width, int height, int color) {
  for (int i = 0; i < width; i++) {
    set_pixel(x + i, y, color);
    set_pixel(x + i, y + height - 1, color);
  }
  for (int i = 0; i < height; i++) {
    set_pixel(x, y + i, color);
    set_pixel(x + width - 1, y + i, color);
  }
}

// Function to draw a filled rectangle with given width and height
void draw_filled_rectangle(int x, int y, int width, int height, int color) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      set_pixel(x + i, y + j, color);
    }
  }
}

// Function to print the image to the console
void print_image() {
  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      printf("%c", image[j][i] == COLOR_BLACK ? ' ' : '*');
    }
    printf("\n");
  }
}

int main() {
  // Initialize the image to all white
  init_image();

  // Draw a black square in the center of the image
  draw_filled_rectangle(MAX_WIDTH / 2 - 10, MAX_HEIGHT / 2 - 10, 20, 20, COLOR_BLACK);

  // Draw a white circle inside the black square
  draw_circle(MAX_WIDTH / 2, MAX_HEIGHT / 2, 5, COLOR_WHITE);

  // Draw a black line from the top-left corner to the bottom-right corner
  draw_line(0, 0, MAX_WIDTH - 1, MAX_HEIGHT - 1, COLOR_BLACK);

  // Draw a white line from the top-right corner to the bottom-left corner
  draw_line(MAX_WIDTH - 1, 0, 0, MAX_HEIGHT - 1, COLOR_WHITE);

  // Print the image to the console
  print_image();

  return 0;
}