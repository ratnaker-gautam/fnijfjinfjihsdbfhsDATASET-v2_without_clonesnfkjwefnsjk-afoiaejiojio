//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a 2D point
typedef struct point {
  double x;
  double y;
} point;

// Define the structure of a 2D line segment
typedef struct line_segment {
  point p1;
  point p2;
} line_segment;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
  return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

// Function to check if a point is on a line segment
int point_on_line_segment(point p, line_segment l) {
  return (distance(p, l.p1) + distance(p, l.p2) == distance(l.p1, l.p2));
}

// Function to check if two line segments intersect
int line_segments_intersect(line_segment l1, line_segment l2) {
  // Check if the two line segments are parallel
  if ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x)) {
    return 0;
  }

  // Check if the two line segments intersect
  double t1 = ((l2.p1.y - l2.p2.y) * (l1.p1.x - l2.p1.x) + (l2.p1.x - l2.p2.x) * (l1.p1.y - l2.p1.y)) / ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x));
  double t2 = ((l1.p1.y - l1.p2.y) * (l2.p1.x - l1.p1.x) + (l1.p1.x - l1.p2.x) * (l2.p1.y - l1.p1.y)) / ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x));

  return (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1);
}

// Main function
int main() {
  // Define two line segments
  line_segment l1 = {{0, 0}, {2, 2}};
  line_segment l2 = {{1, 1}, {3, 3}};

  // Check if the two line segments intersect
  int intersect = line_segments_intersect(l1, l2);

  // Print the result
  if (intersect) {
    printf("The two line segments intersect.\n");
  } else {
    printf("The two line segments do not intersect.\n");
  }

  return 0;
}