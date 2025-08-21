//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct Point {
  double x;
  double y;
} Point;

// Define the structure of a line segment in 2D space
typedef struct LineSegment {
  Point p1;
  Point p2;
} LineSegment;

// Define the structure of a circle in 2D space
typedef struct Circle {
  Point center;
  double radius;
} Circle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to determine if a point lies on a line segment
int pointOnLineSegment(Point p, LineSegment line) {
  double epsilon = 1e-6;
  return fabs(distance(p, line.p1) + distance(p, line.p2) - distance(line.p1, line.p2)) < epsilon;
}

// Function to determine if two line segments intersect
int lineSegmentsIntersect(LineSegment line1, LineSegment line2) {
  double epsilon = 1e-6;

  // Check if the line segments are collinear
  double dx1 = line1.p2.x - line1.p1.x;
  double dy1 = line1.p2.y - line1.p1.y;
  double dx2 = line2.p2.x - line2.p1.x;
  double dy2 = line2.p2.y - line2.p1.y;
  if (fabs(dx1 * dy2 - dx2 * dy1) < epsilon) {
    return 0;
  }

  // Check if the line segments intersect
  double s1 = (line2.p1.x - line1.p1.x) * dy2 - (line2.p1.y - line1.p1.y) * dx2;
  double s2 = (line2.p2.x - line1.p1.x) * dy2 - (line2.p2.y - line1.p1.y) * dx2;
  double s3 = (line1.p1.x - line2.p1.x) * dy1 - (line1.p1.y - line2.p1.y) * dx1;
  double s4 = (line1.p2.x - line2.p1.x) * dy1 - (line1.p2.y - line2.p1.y) * dx1;
  return (s1 * s2 < epsilon) && (s3 * s4 < epsilon);
}

// Function to determine if a point lies inside a circle
int pointInCircle(Point p, Circle circle) {
  double epsilon = 1e-6;
  return distance(p, circle.center) < circle.radius + epsilon;
}

// Function to determine if two circles intersect
int circlesIntersect(Circle circle1, Circle circle2) {
  double epsilon = 1e-6;
  double distanceBetweenCenters = distance(circle1.center, circle2.center);
  return distanceBetweenCenters < circle1.radius + circle2.radius + epsilon;
}

// Main function
int main() {
  // Define some points, line segments, and circles
  Point p1 = {0, 0};
  Point p2 = {10, 0};
  LineSegment line1 = {p1, p2};
  Circle circle1 = {{5, 0}, 5};

  Point p3 = {5, 5};
  LineSegment line2 = {p3, p1};

  Circle circle2 = {{0, 5}, 5};

  // Check if a point lies on a line segment
  if (pointOnLineSegment(p3, line1)) {
    printf("Point p3 lies on line segment line1.\n");
  } else {
    printf("Point p3 does not lie on line segment line1.\n");
  }

  // Check if two line segments intersect
  if (lineSegmentsIntersect(line1, line2)) {
    printf("Line segments line1 and line2 intersect.\n");
  } else {
    printf("Line segments line1 and line2 do not intersect.\n");
  }

  // Check if a point lies inside a circle
  if (pointInCircle(p3, circle1)) {
    printf("Point p3 lies inside circle circle1.\n");
  } else {
    printf("Point p3 does not lie inside circle circle1.\n");
  }

  // Check if two circles intersect
  if (circlesIntersect(circle1, circle2)) {
    printf("Circles circle1 and circle2 intersect.\n");
  } else {
    printf("Circles circle1 and circle2 do not intersect.\n");
  }

  return 0;
}