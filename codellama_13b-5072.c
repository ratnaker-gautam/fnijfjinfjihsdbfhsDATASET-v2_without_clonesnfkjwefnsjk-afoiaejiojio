//Code Llama-13B DATASET v1.0 Category: Geometric algorithms ; Style: grateful
// Grateful Geometric Algorithms Example Program

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Struct to represent a point
struct Point {
  float x;
  float y;
};

// Struct to represent a line
struct Line {
  struct Point start;
  struct Point end;
};

// Function to calculate the slope of a line
float calculateSlope(struct Line line) {
  return (line.end.y - line.start.y) / (line.end.x - line.start.x);
}

// Function to calculate the y-intercept of a line
float calculateYIntercept(struct Line line, float slope) {
  return line.start.y - slope * line.start.x;
}

// Function to check if a point is on the line
int isPointOnLine(struct Point point, struct Line line) {
  float slope = calculateSlope(line);
  float yIntercept = calculateYIntercept(line, slope);
  float y = slope * point.x + yIntercept;
  return (fabs(y - point.y) < 0.001);
}

// Function to check if a point is on the same line
int isPointOnSameLine(struct Point point1, struct Point point2, struct Point point3) {
  struct Line line1 = { point1, point2 };
  struct Line line2 = { point2, point3 };
  float slope1 = calculateSlope(line1);
  float slope2 = calculateSlope(line2);
  return (fabs(slope1 - slope2) < 0.001);
}

int main() {
  struct Point point1 = { 1, 1 };
  struct Point point2 = { 2, 2 };
  struct Point point3 = { 3, 3 };
  struct Point point4 = { 4, 4 };
  struct Line line1 = { point1, point2 };
  struct Line line2 = { point2, point3 };
  struct Line line3 = { point3, point4 };

  printf("Point1: (%.2f, %.2f)\n", point1.x, point1.y);
  printf("Point2: (%.2f, %.2f)\n", point2.x, point2.y);
  printf("Point3: (%.2f, %.2f)\n", point3.x, point3.y);
  printf("Point4: (%.2f, %.2f)\n", point4.x, point4.y);

  printf("Line1: %.2f\n", calculateSlope(line1));
  printf("Line2: %.2f\n", calculateSlope(line2));
  printf("Line3: %.2f\n", calculateSlope(line3));

  printf("Is point1 on line1? %d\n", isPointOnLine(point1, line1));
  printf("Is point2 on line2? %d\n", isPointOnLine(point2, line2));
  printf("Is point3 on line3? %d\n", isPointOnLine(point3, line3));

  printf("Is point1 on same line as point2 and point3? %d\n", isPointOnSameLine(point1, point2, point3));
  printf("Is point2 on same line as point3 and point4? %d\n", isPointOnSameLine(point2, point3, point4));

  return 0;
}