//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Romeo and Juliet style geometric algorithms

// The Montagues
typedef struct point {
  double x;
  double y;
} point;

// The Capulets
typedef struct line {
  point p1;
  point p2;
} line;

// Create a point
point create_point(double x, double y) {
  point p;
  p.x = x;
  p.y = y;
  return p;
}

// Create a line
line create_line(point p1, point p2) {
  line l;
  l.p1 = p1;
  l.p2 = p2;
  return l;
}

// Distance between two points
double distance(point p1, point p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Intersection of two lines
point intersection(line l1, line l2) {
  double x1 = l1.p1.x;
  double y1 = l1.p1.y;
  double x2 = l1.p2.x;
  double y2 = l1.p2.y;
  double x3 = l2.p1.x;
  double y3 = l2.p1.y;
  double x4 = l2.p2.x;
  double y4 = l2.p2.y;

  double denominator = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

  if (denominator == 0) {
    // Lines are parallel
    return create_point(NAN, NAN);
  }

  double ua = ((x4 - x3) * (y1 - y3) - (y4 - y3) * (x1 - x3)) / denominator;
  double ub = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / denominator;

  if (ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1) {
    // Intersection point
    return create_point(x1 + ua * (x2 - x1), y1 + ua * (y2 - y1));
  } else {
    // No intersection
    return create_point(NAN, NAN);
  }
}

// Main function
int main() {
  // Create two points
  point p1 = create_point(0, 0);
  point p2 = create_point(1, 1);

  // Create two lines
  line l1 = create_line(p1, p2);
  line l2 = create_line(create_point(1, 0), create_point(0, 1));

  // Find the intersection point
  point intersection_point = intersection(l1, l2);

  // Print the intersection point
  printf("Intersection point: (%f, %f)\n", intersection_point.x, intersection_point.y);

  return 0;
}