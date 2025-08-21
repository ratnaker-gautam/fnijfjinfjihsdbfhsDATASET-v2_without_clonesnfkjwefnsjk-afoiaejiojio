//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
  int x, y;
} coord;

// Function to print a line
void line(coord a, coord b) {
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  float dist = sqrt(dx * dx + dy * dy);
  float angle = atan2(dy, dx);
  int i;
  for (i = 0; i < dist; i++) {
    float x = a.x + i * dx / dist;
    float y = a.y + i * dy / dist;
    printf("(%d, %d) ", (int)x, (int)y);
  }
}

// Function to print a rectangle
void rectangle(coord a, coord b, coord c, coord d) {
  printf("\n");
  line(a, b);
  printf("\n");
  line(b, c);
  printf("\n");
  line(c, a);
  printf("\n");
  line(d, b);
  printf("\n");
}

// Function to print a circle
void circle(coord center, float radius) {
  printf("\n");
  float x, y;
  for (float angle = 0; angle <= 2 * M_PI; angle += M_PI / 100) {
    x = center.x + radius * cos(angle);
    y = center.y + radius * sin(angle);
    printf("(%d, %d) ", (int)x, (int)y);
  }
  printf("\n");
}

// Function to print a triangle
void triangle(coord a, coord b, coord c) {
  printf("\n");
  line(a, b);
  printf("\n");
  line(b, c);
  printf("\n");
  line(c, a);
  printf("\n");
}

// Function to print a spiral
void spiral(int n) {
  printf("\n");
  coord center = {0, 0};
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      coord a = {center.x - n / 2 + i, center.y - n / 2 + j};
      coord b = {center.x - n / 2 + i + 1, center.y - n / 2 + j};
      coord c = {center.x - n / 2 + i + 1, center.y - n / 2 + j + 1};
      coord d = {center.x - n / 2 + i, center.y - n / 2 + j + 1};
      rectangle(a, b, c, d);
      printf(" ");
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Print a line
  line((coord){0, 0}, (coord){10, 10});

  // Print a rectangle
  rectangle((coord){0, 0}, (coord){10, 0}, (coord){10, 10}, (coord){0, 10});

  // Print a circle
  circle((coord){0, 0}, 5);

  // Print a triangle
  triangle((coord){0, 0}, (coord){10, 0}, (coord){5, 10});

  // Print a spiral
  spiral(10);

  // Print a recursive pattern
  int i;
  for (i = 0; i < 10; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (i = 9; i >= 0; i--) {
    printf("%d ", i);
  }
  printf("\n");
  for (i = 0; i < 10; i++) {
    for (int j = 0; j < i; j++) {
      printf("%d ", i);
    }
    printf("\n");
  }
  return 0;
}