//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct {
  double x;
  double y;
} Point;

// Define the structure of a circle
typedef struct {
  Point center;
  double radius;
} Circle;

// Function to check if a point is inside a circle
int is_inside_circle(Circle circle, Point point) {
  double dx = point.x - circle.center.x;
  double dy = point.y - circle.center.y;
  double distance = sqrt(dx * dx + dy * dy);
  return distance <= circle.radius;
}

// Function to find the intersection points of two circles
void find_intersection_points(Circle circle1, Circle circle2, Point *intersection1, Point *intersection2) {
  double dx = circle1.center.x - circle2.center.x;
  double dy = circle1.center.y - circle2.center.y;
  double d = sqrt(dx * dx + dy * dy);

  // Check if the circles do not intersect
  if (d > circle1.radius + circle2.radius) {
    *intersection1 = (Point) {-1, -1};
    *intersection2 = (Point) {-1, -1};
    return;
  }

  // Check if the circles are concentric
  if (d == 0) {
    *intersection1 = (Point) {-1, -1};
    *intersection2 = (Point) {-1, -1};
    return;
  }

  // Calculate the distance from circle1's center to the line connecting the centers of the circles
  double h = (circle1.radius * circle1.radius - circle2.radius * circle2.radius + d * d) / (2 * d);

  // Calculate the coordinates of the intersection points
  double x1 = circle1.center.x + h * dx / d;
  double y1 = circle1.center.y + h * dy / d;
  double x2 = circle1.center.x - h * dx / d;
  double y2 = circle1.center.y - h * dy / d;

  *intersection1 = (Point) {x1, y1};
  *intersection2 = (Point) {x2, y2};
}

int main() {
  // Define two circles
  Circle circle1 = {
    .center = {1, 2},
    .radius = 3
  };

  Circle circle2 = {
    .center = {4, 5},
    .radius = 2
  };

  // Check if a point is inside a circle
  Point point = {3, 4};
  int is_inside = is_inside_circle(circle1, point);
  printf("The point (%.1f, %.1f) is %s inside the circle\n", point.x, point.y, is_inside ? "" : "not");

  // Find the intersection points of two circles
  Point intersection1, intersection2;
  find_intersection_points(circle1, circle2, &intersection1, &intersection2);
  printf("The intersection points of the two circles are: (%.1f, %.1f) and (%.1f, %.1f)\n", intersection1.x, intersection1.y, intersection2.x, intersection2.y);

  return 0;
}