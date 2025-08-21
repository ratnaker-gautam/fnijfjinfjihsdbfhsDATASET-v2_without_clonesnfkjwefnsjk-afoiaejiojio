//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  double x;
  double y;
} Point;

typedef struct {
  Point p1;
  Point p2;
} LineSegment;

// Compute the distance between two points
double distance(Point p1, Point p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Check if two line segments intersect
int intersect(LineSegment l1, LineSegment l2) {
  // Compute the slope and y-intercept of each line
  double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
  double b1 = l1.p1.y - m1 * l1.p1.x;
  double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);
  double b2 = l2.p1.y - m2 * l2.p1.x;

  // Check if the lines are parallel
  if (m1 == m2) {
    return 0;
  }

  // Compute the x-coordinate of the intersection point
  double x = (b2 - b1) / (m1 - m2);

  // Check if the intersection point is on both line segments
  if (x >= l1.p1.x && x <= l1.p2.x && x >= l2.p1.x && x <= l2.p2.x) {
    return 1;
  } else {
    return 0;
  }
}

int main() {
  // Create two line segments
  LineSegment l1 = {{0, 0}, {1, 1}};
  LineSegment l2 = {{0, 1}, {1, 0}};

  // Check if the line segments intersect
  int intersect_flag = intersect(l1, l2);

  // Print the result
  if (intersect_flag) {
    printf("The line segments intersect.\n");
  } else {
    printf("The line segments do not intersect.\n");
  }

  return 0;
}