//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the pixel art canvas size
#define WIDTH 100
#define HEIGHT 100

// Define the colors used in the pixel art
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4

// Define the brush size
#define BRUSH_SIZE 5

// Create the pixel art canvas
unsigned char canvas[WIDTH][HEIGHT];

// Initialize the pixel art canvas
void init_canvas() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      canvas[i][j] = WHITE;
    }
  }
}

// Draw a line on the pixel art canvas
void draw_line(int x1, int y1, int x2, int y2, unsigned char color) {
  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);
  int sx = (x2 - x1) > 0 ? 1 : -1;
  int sy = (y2 - y1) > 0 ? 1 : -1;
  int err = dx - dy;

  while (1) {
    canvas[x1][y1] = color;
    if (x1 == x2 && y1 == y2) {
      break;
    }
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

// Draw a circle on the pixel art canvas
void draw_circle(int x, int y, int radius, unsigned char color) {
  int x1 = x - radius;
  int y1 = y - radius;
  int x2 = x + radius;
  int y2 = y + radius;

  for (int i = x1; i <= x2; i++) {
    for (int j = y1; j <= y2; j++) {
      if ((i - x) * (i - x) + (j - y) * (j - y) <= radius * radius) {
        canvas[i][j] = color;
      }
    }
  }
}

// Fill a region on the pixel art canvas with a color
void fill_region(int x, int y, unsigned char color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  if (canvas[x][y] != WHITE) {
    return;
  }

  canvas[x][y] = color;

  fill_region(x + 1, y, color);
  fill_region(x - 1, y, color);
  fill_region(x, y + 1, color);
  fill_region(x, y - 1, color);
}
void randomizeThePixels(){
  for(int i=0; i<WIDTH ;i++){
    for(int j=0; j<HEIGHT ;j++){
      canvas[i][j]=(rand()%2 == 0)? BLACK: WHITE;
    }
  }
}
// Generate random pixel art
void generate_pixel_art() {
  // Initialize the random number generator
  srand(time(NULL));
 
  randomizeThePixels();
  // Draw some random lines
  for (int i = 0; i < 100; i++) {
    int x1 = rand() % WIDTH;
    int y1 = rand() % HEIGHT;
    int x2 = rand() % WIDTH;
    int y2 = rand() % HEIGHT;
    draw_line(x1, y1, x2, y2, BLACK);
  }

  // Draw some random circles
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int radius = rand() % 10 + 1;
    draw_circle(x, y, radius, BLACK);
  }

  // Fill some random regions with color
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    fill_region(x, y, BLACK);
  }
}

// Save the pixel art to a file
void save_pixel_art(char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp == NULL) {
    printf("Error: could not open file %s for writing\n", filename);
    return;
  }

  // Write the pixel art header
  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

  // Write the pixel art data
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      fprintf(fp, "%d %d %d\n", canvas[i][j], canvas[i][j], canvas[i][j]);
    }
  }

  fclose(fp);
}

// Main function
int main() {
  // Initialize the pixel art canvas
  init_canvas();

  // Generate random pixel art
  generate_pixel_art();

  // Save the pixel art to a file
  save_pixel_art("pixel_art.ppm");

  return 0;
}