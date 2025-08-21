//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: mathematical
// Recursive Fractal Generator

#include <stdio.h>
#include <stdlib.h>

// Function to draw a line segment
void line(int x1, int y1, int x2, int y2) {
  printf("drawing line from (%d, %d) to (%d, %d)\n", x1, y1, x2, y2);
}

// Function to draw a rectangle
void rectangle(int x, int y, int w, int h) {
  printf("drawing rectangle at (%d, %d) with size %dx%d\n", x, y, w, h);
}

// Function to draw a circle
void circle(int x, int y, int r) {
  printf("drawing circle at (%d, %d) with radius %d\n", x, y, r);
}

// Function to draw a triangle
void triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
  printf("drawing triangle from (%d, %d) to (%d, %d) to (%d, %d)\n", x1, y1, x2, y2, x3, y3);
}

// Function to draw a fractal
void fractal(int n) {
  if (n == 0) {
    return;
  }

  // Draw a line segment
  line(0, 0, n, n);

  // Draw a rectangle
  rectangle(n / 2, n / 2, n / 2, n / 2);

  // Draw a circle
  circle(n / 2, n / 2, n / 2);

  // Draw a triangle
  triangle(0, 0, n / 2, n / 2, n / 2, n / 2);

  // Recursively call fractal with n-1
  fractal(n - 1);
}

int main() {
  fractal(10);
  return 0;
}