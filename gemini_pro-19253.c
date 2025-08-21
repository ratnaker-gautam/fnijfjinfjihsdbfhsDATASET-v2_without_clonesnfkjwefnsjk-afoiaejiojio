//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

typedef struct Point {
  double x, y;
} Point;

typedef struct Line {
  Point p1, p2;
} Line;

typedef struct Circle {
  Point c;
  double r;
} Circle;

typedef struct Rectangle {
  Point p1, p2;
} Rectangle;

typedef struct Triangle {
  Point p1, p2, p3;
} Triangle;

double distance(Point p1, Point p2) {
  return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

double area(Triangle t) {
  double a = distance(t.p1, t.p2);
  double b = distance(t.p2, t.p3);
  double c = distance(t.p3, t.p1);
  double s = (a + b + c) / 2;
  return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle t) {
  double a = distance(t.p1, t.p2);
  double b = distance(t.p2, t.p3);
  double c = distance(t.p3, t.p1);
  return a + b + c;
}

int main() {
  // Create a triangle
  Triangle t = {{0, 0}, {1, 0}, {0, 1}};

  // Print the area and perimeter of the triangle
  printf("Area: %.2f\n", area(t));
  printf("Perimeter: %.2f\n", perimeter(t));

  return 0;
}