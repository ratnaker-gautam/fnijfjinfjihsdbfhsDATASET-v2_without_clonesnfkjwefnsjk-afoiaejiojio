//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to represent a point in 2D space
typedef struct {
  double x;
  double y;
} Point;

// Define a structure to represent a line segment
typedef struct {
  Point p1;
  Point p2;
} LineSegment;

// Function to check if two line segments intersect
int doIntersect(LineSegment l1, LineSegment l2) {
  // Get the slopes of the two line segments
  double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
  double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);

  // Check if the slopes are equal (parallel lines)
  if (m1 == m2) {
    return 0;
  }

  // Get the y-intercepts of the two line segments
  double b1 = l1.p1.y - m1 * l1.p1.x;
  double b2 = l2.p1.y - m2 * l2.p1.x;

  // Check if the y-intercepts are equal (coincident lines)
  if (b1 == b2) {
    return 0;
  }

  // Calculate the x-coordinate of the intersection point
  double x = (b2 - b1) / (m1 - m2);

  // Calculate the y-coordinate of the intersection point
  double y = m1 * x + b1;

  // Check if the intersection point is on both line segments
  if ((x >= l1.p1.x && x <= l1.p2.x) && (x >= l2.p1.x && x <= l2.p2.x) &&
      (y >= l1.p1.y && y <= l1.p2.y) && (y >= l2.p1.y && y <= l2.p2.y)) {
    return 1;
  }

  // Otherwise, the line segments do not intersect
  return 0;
}

int main() {
  // Define two line segments
  LineSegment l1 = {{1, 1}, {4, 4}};
  LineSegment l2 = {{2, 2}, {5, 5}};

  // Check if the line segments intersect
  int intersect = doIntersect(l1, l2);

  // Print the result
  if (intersect) {
    printf("The line segments intersect.\n");
  } else {
    printf("The line segments do not intersect.\n");
  }

  return 0;
}