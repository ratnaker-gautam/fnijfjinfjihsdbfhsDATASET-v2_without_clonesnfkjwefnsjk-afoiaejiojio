//Code Llama-13B DATASET v1.0 Category: Geometric algorithms ; Style: careful
// Geometric algorithms example program in C
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structures for storing points and lines
typedef struct {
  double x;
  double y;
} Point;

typedef struct {
  Point p1;
  Point p2;
} Line;

// Function for finding the distance between two points
double distance(Point p1, Point p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function for finding the slope of a line
double slope(Line line) {
  return (line.p2.y - line.p1.y) / (line.p2.x - line.p1.x);
}

// Function for finding the y-intercept of a line
double yIntercept(Line line, double x) {
  return line.p1.y + slope(line) * (x - line.p1.x);
}

// Function for finding the intersection point of two lines
Point intersection(Line line1, Line line2) {
  Point p;
  p.x = (line2.p2.y - line2.p1.y) / slope(line1) - slope(line1) * line1.p1.x;
  p.y = slope(line1) * (p.x - line1.p1.x) + line1.p1.y;
  return p;
}

// Main function
int main() {
  // Define two lines
  Line line1, line2;
  line1.p1.x = 1;
  line1.p1.y = 1;
  line1.p2.x = 3;
  line1.p2.y = 3;
  line2.p1.x = 2;
  line2.p1.y = 4;
  line2.p2.x = 4;
  line2.p2.y = 2;

  // Find the distance between the points
  double distance1 = distance(line1.p1, line2.p1);
  double distance2 = distance(line1.p2, line2.p2);

  // Find the slope and y-intercept of the lines
  double slope1 = slope(line1);
  double slope2 = slope(line2);
  double yIntercept1 = yIntercept(line1, line1.p1.x);
  double yIntercept2 = yIntercept(line2, line2.p1.x);

  // Find the intersection point of the lines
  Point intersectionPoint = intersection(line1, line2);

  // Print the results
  printf("Distance between line1.p1 and line2.p1: %.2f\n", distance1);
  printf("Distance between line1.p2 and line2.p2: %.2f\n", distance2);
  printf("Slope of line1: %.2f\n", slope1);
  printf("Slope of line2: %.2f\n", slope2);
  printf("Y-intercept of line1: %.2f\n", yIntercept1);
  printf("Y-intercept of line2: %.2f\n", yIntercept2);
  printf("Intersection point: (%.2f, %.2f)\n", intersectionPoint.x, intersectionPoint.y);

  return 0;
}