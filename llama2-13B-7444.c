//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Function to draw a single triangle
void drawTriangle(int x, int y, int size) {
  // Top line
  printf("\\ ");
  for (int i = 0; i < size; i++) {
    printf(" /_\\");
  }
  printf("\n");

  // Left line
  for (int i = 0; i < size; i++) {
    printf("|   ");
  }
  printf("\n");

  // Right line
  for (int i = 0; i < size; i++) {
    printf("|   ");
  }
  printf("\n");

  // Bottom line
  printf(" \\ ");
  for (int i = 0; i < size; i++) {
    printf("_/");
  }
  printf("\n");
}

// Function to draw the Sierpinski Triangle
void drawSierpinskiTriangle(int size) {
  // Draw the triangle with size = 3
  drawTriangle(0, 0, 3);

  // Draw the triangle with size = 2 inside the previous triangle
  drawTriangle(0, 0, 2);

  // Draw the triangle with size = 1 inside the previous triangle
  drawTriangle(0, 0, 1);
}

int main() {
  // Call the function to draw the Sierpinski Triangle
  drawSierpinskiTriangle(5);

  return 0;
}