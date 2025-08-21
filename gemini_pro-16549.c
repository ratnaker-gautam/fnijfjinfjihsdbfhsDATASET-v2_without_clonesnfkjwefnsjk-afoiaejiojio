//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the struct of a point in 2D space
typedef struct {
  double x;
  double y;
} Point;

// Define the struct of a line segment in 2D space
typedef struct {
  Point p1;
  Point p2;
} LineSegment;

// Define the function to calculate the distance between two points
double distance(Point p1, Point p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Define the function to calculate the slope of a line segment
double slope(LineSegment ls) {
  return (ls.p2.y - ls.p1.y) / (ls.p2.x - ls.p1.x);
}

// Define the function to calculate the y-intercept of a line segment
double y_intercept(LineSegment ls) {
  return ls.p1.y - slope(ls) * ls.p1.x;
}

// Define the function to check if two line segments intersect
int intersect(LineSegment ls1, LineSegment ls2) {
  // Calculate the slopes and y-intercepts of the two line segments
  double m1 = slope(ls1);
  double b1 = y_intercept(ls1);
  double m2 = slope(ls2);
  double b2 = y_intercept(ls2);

  // Check if the slopes are equal
  if (m1 == m2) {
    // Check if the y-intercepts are equal
    if (b1 == b2) {
      // The line segments are collinear and may intersect
      // Check if the x-ranges of the line segments overlap
      if ((ls1.p1.x < ls2.p1.x && ls1.p2.x > ls2.p1.x) ||
          (ls1.p1.x > ls2.p1.x && ls1.p2.x < ls2.p1.x)) {
        return 1;
      } else {
        return 0;
      }
    } else {
      // The line segments are parallel and do not intersect
      return 0;
    }
  } else {
    // The line segments are not parallel and may intersect
    // Calculate the x-coordinate of the intersection point
    double x = (b2 - b1) / (m1 - m2);

    // Check if the x-coordinate of the intersection point is within the x-ranges of both line segments
    if ((x >= ls1.p1.x && x <= ls1.p2.x) &&
        (x >= ls2.p1.x && x <= ls2.p2.x)) {
      return 1;
    } else {
      return 0;
    }
  }
}

// Define the main function
int main() {
  // Create two line segments
  LineSegment ls1 = {{1, 1}, {5, 5}};
  LineSegment ls2 = {{2, 2}, {6, 6}};

  // Check if the two line segments intersect
  int result = intersect(ls1, ls2);

  // Print the result
  if (result) {
    printf("The two line segments intersect.\n");
  } else {
    printf("The two line segments do not intersect.\n");
  }

  return 0;
}