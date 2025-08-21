//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: irregular
// This program is a work of art, not a functional piece of code
// Please do not attempt to understand its inner workings

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159

struct Point {
  int x;
  int y;
};

struct Line {
  struct Point start;
  struct Point end;
};

struct Circle {
  struct Point center;
  int radius;
};

void drawCircle(struct Circle circle) {
  int x = circle.center.x;
  int y = circle.center.y;
  int radius = circle.radius;

  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      if (distance(x, y, i, j) < radius) {
        printf("*");
      }
    }
  }
}

int distance(int x1, int y1, int x2, int y2) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  return sqrt(dx * dx + dy * dy);
}

int main() {
  struct Circle circle;
  circle.center.x = 10;
  circle.center.y = 20;
  circle.radius = 5;

  drawCircle(circle);

  return 0;
}