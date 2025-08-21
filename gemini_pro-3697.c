//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct point {
  double x;
  double y;
} point;

// Define a line segment in 2D space
typedef struct line_segment {
  point p1;
  point p2;
} line_segment;

// Function to check if two line segments intersect
int do_line_segments_intersect(line_segment l1, line_segment l2) {
  // Check if the line segments are parallel
  double dx1 = l1.p2.x - l1.p1.x;
  double dy1 = l1.p2.y - l1.p1.y;
  double dx2 = l2.p2.x - l2.p1.x;
  double dy2 = l2.p2.y - l2.p1.y;
  if (dx1 * dy2 - dy1 * dx2 == 0) {
    return 0;
  }

  // Check if the line segments intersect
  double t1 = ((l2.p1.x - l1.p1.x) * dy2 - (l2.p1.y - l1.p1.y) * dx2) / (dx1 * dy2 - dy1 * dx2);
  double t2 = ((l2.p1.x - l1.p1.x) * dy1 - (l2.p1.y - l1.p1.y) * dx1) / (dx1 * dy2 - dy1 * dx2);
  if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
    return 1;
  }

  return 0;
}

// Main function
int main() {
  // Define two line segments
  line_segment l1 = {{1, 1}, {2, 2}};
  line_segment l2 = {{3, 3}, {4, 4}};

  // Check if the line segments intersect
  if (do_line_segments_intersect(l1, l2)) {
    printf("The line segments intersect.\n");
  } else {
    printf("The line segments do not intersect.\n");
  }

  return 0;
}