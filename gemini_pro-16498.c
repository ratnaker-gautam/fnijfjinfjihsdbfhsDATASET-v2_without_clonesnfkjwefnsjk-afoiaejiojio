//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct Point {
  float x;
  float y;
} Point;

// Define the structure of a line segment in 2D space
typedef struct LineSegment {
  Point p1;
  Point p2;
} LineSegment;

// Define the structure of a circle in 2D space
typedef struct Circle {
  Point center;
  float radius;
} Circle;

// Function to calculate the distance between two points
float distance(Point p1, Point p2) {
  return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is on a line segment
int point_on_line_segment(Point p, LineSegment ls) {
  // Check if the point is on the same line as the line segment
  if (fabs(ls.p1.x - ls.p2.x) < 0.0001 && fabs(p.x - ls.p1.x) < 0.0001) {
    return 1;
  } else if (fabs(ls.p1.y - ls.p2.y) < 0.0001 && fabs(p.y - ls.p1.y) < 0.0001) {
    return 1;
  }

  // Check if the point is between the endpoints of the line segment
  if ((p.x > ls.p1.x && p.x < ls.p2.x) || (p.x < ls.p1.x && p.x > ls.p2.x)) {
    return 1;
  } else if ((p.y > ls.p1.y && p.y < ls.p2.y) || (p.y < ls.p1.y && p.y > ls.p2.y)) {
    return 1;
  }

  // Otherwise, the point is not on the line segment
  return 0;
}

// Function to check if a line segment intersects a circle
int line_segment_intersects_circle(LineSegment ls, Circle c) {
  // Find the distance between the midpoint of the line segment and the center of the circle
  Point midpoint = {(ls.p1.x + ls.p2.x) / 2, (ls.p1.y + ls.p2.y) / 2};
  float distance_to_center = distance(midpoint, c.center);

  // Check if the distance between the midpoint of the line segment and the center of the circle is less than the radius of the circle
  if (distance_to_center < c.radius) {
    return 1;
  }

  // Otherwise, the line segment does not intersect the circle
  return 0;
}

int main() {
  // Define a point, a line segment, and a circle
  Point p = {0, 0};
  LineSegment ls = {{0, 0}, {1, 1}};
  Circle c = {{0, 0}, 1};

  // Check if the point is on the line segment
  if (point_on_line_segment(p, ls)) {
    printf("The point is on the line segment\n");
  } else {
    printf("The point is not on the line segment\n");
  }

  // Check if the line segment intersects the circle
  if (line_segment_intersects_circle(ls, c)) {
    printf("The line segment intersects the circle\n");
  } else {
    printf("The line segment does not intersect the circle\n");
  }

  return 0;
}