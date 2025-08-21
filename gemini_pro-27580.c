//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the point struct
typedef struct {
  double x;
  double y;
} point;

// Define the line struct
typedef struct {
  point p1;
  point p2;
} line;

// Define the circle struct
typedef struct {
  point center;
  double radius;
} circle;

// Function to create a point
point create_point(double x, double y) {
  point p;
  p.x = x;
  p.y = y;
  return p;
}

// Function to create a line
line create_line(point p1, point p2) {
  line l;
  l.p1 = p1;
  l.p2 = p2;
  return l;
}

// Function to create a circle
circle create_circle(point center, double radius) {
  circle c;
  c.center = center;
  c.radius = radius;
  return c;
}

// Function to check if two points are equal
int are_points_equal(point p1, point p2) {
  return (p1.x == p2.x && p1.y == p2.y);
}

// Function to check if two lines are parallel
int are_lines_parallel(line l1, line l2) {
  return (l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x);
}

// Function to check if two lines are perpendicular
int are_lines_perpendicular(line l1, line l2) {
  return (l1.p1.x - l1.p2.x) * (l2.p1.x - l2.p2.x) + (l1.p1.y - l1.p2.y) * (l2.p1.y - l2.p2.y) == 0;
}

// Function to check if a point is on a line
int is_point_on_line(point p, line l) {
  return (p.x - l.p1.x) * (l.p2.y - l.p1.y) == (p.y - l.p1.y) * (l.p2.x - l.p1.x);
}

// Function to check if a point is inside a circle
int is_point_inside_circle(point p, circle c) {
  return (p.x - c.center.x) * (p.x - c.center.x) + (p.y - c.center.y) * (p.y - c.center.y) < c.radius * c.radius;
}

// Function to check if two circles intersect
int do_circles_intersect(circle c1, circle c2) {
  return (c1.center.x - c2.center.x) * (c1.center.x - c2.center.x) + (c1.center.y - c2.center.y) * (c1.center.y - c2.center.y) < (c1.radius + c2.radius) * (c1.radius + c2.radius);
}

// Function to print a point
void print_point(point p) {
  printf("(%lf, %lf)\n", p.x, p.y);
}

// Function to print a line
void print_line(line l) {
  printf("Line: ");
  print_point(l.p1);
  print_point(l.p2);
  printf("\n");
}

// Function to print a circle
void print_circle(circle c) {
  printf("Circle: ");
  print_point(c.center);
  printf("Radius: %lf\n", c.radius);
}

// Main function
int main() {
  // Create two points
  point p1 = create_point(0, 0);
  point p2 = create_point(1, 1);

  // Create a line
  line l = create_line(p1, p2);

  // Create a circle
  circle c = create_circle(p1, 1);

  // Print the point, line, and circle
  print_point(p1);
  print_line(l);
  print_circle(c);

  // Check if the two points are equal
  if (are_points_equal(p1, p2)) {
    printf("The two points are equal.\n");
  } else {
    printf("The two points are not equal.\n");
  }

  // Check if the two lines are parallel
  if (are_lines_parallel(l, l)) {
    printf("The two lines are parallel.\n");
  } else {
    printf("The two lines are not parallel.\n");
  }

  // Check if the two lines are perpendicular
  if (are_lines_perpendicular(l, l)) {
    printf("The two lines are perpendicular.\n");
  } else {
    printf("The two lines are not perpendicular.\n");
  }

  // Check if a point is on a line
  if (is_point_on_line(p1, l)) {
    printf("The point is on the line.\n");
  } else {
    printf("The point is not on the line.\n");
  }

  // Check if a point is inside a circle
  if (is_point_inside_circle(p1, c)) {
    printf("The point is inside the circle.\n");
  } else {
    printf("The point is not inside the circle.\n");
  }

  // Check if two circles intersect
  if (do_circles_intersect(c, c)) {
    printf("The two circles intersect.\n");
  } else {
    printf("The two circles do not intersect.\n");
  }

  return 0;
}