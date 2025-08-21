//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: satisfied
// This program prints a creative and colorful pattern

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH  1024
#define HEIGHT 768

// Define colors and patterns
#define RED  0xFF0000
#define GREEN 0x00FF00
#define BLUE  0x0000FF
#define YELLOW 0xFFFF00
#define PURPLE 0xFF00FF
#define CIRCLE 1
#define SQUARE 2

// Define a function to print a single pixel
void printPixel(int x, int y, int color) {
  printf("%c", color & 0xFF);
}

// Define a function to print a line of pixels
void printLine(int x1, int y1, int x2, int y2, int color) {
  for (int i = x1; i <= x2; i++) {
    printPixel(i, y1, color);
  }
}

// Define a function to print a rectangle of pixels
void printRectangle(int x1, int y1, int x2, int y2, int color) {
  for (int i = x1; i <= x2; i++) {
    for (int j = y1; j <= y2; j++) {
      printPixel(i, j, color);
    }
  }
}

// Define a function to print a circle of pixels
void printCircle(int x, int y, int radius, int color) {
  int x0 = x - radius;
  int y0 = y - radius;
  int x1 = x + radius;
  int y1 = y + radius;
  for (int i = x0; i <= x1; i++) {
    for (int j = y0; j <= y1; j++) {
      printPixel(i, j, color);
    }
  }
}

// Define a function to print a random pattern
void printRandomPattern(int width, int height) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      int color = rand() % 7;
      printPixel(i, j, color);
    }
  }
}

int main() {
  // Set the screen size and title
  printf("Screen size: %dx%d\n", WIDTH, HEIGHT);
  printf("Title: %s\n", "Satisfied Pattern Printer");

  // Print a creative and colorful pattern
  printRandomPattern(WIDTH, HEIGHT);

  // Print a circle of pixels
  printCircle(WIDTH/2, HEIGHT/2, 100, YELLOW);

  // Print a square of pixels
  printRectangle(WIDTH/4, HEIGHT/4, WIDTH/2, HEIGHT/2, GREEN);

  // Print a line of pixels
  printLine(WIDTH/4, HEIGHT/4, WIDTH/2, HEIGHT/2, BLUE);

  // Print a random pattern again
  printRandomPattern(WIDTH, HEIGHT);

  return 0;
}