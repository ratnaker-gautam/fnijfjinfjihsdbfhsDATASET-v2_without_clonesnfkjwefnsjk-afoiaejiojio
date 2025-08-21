//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct point {
  double x;
  double y;
} point_t;

// Define the structure of a line in 2D space
typedef struct line {
  point_t p1;
  point_t p2;
} line_t;

// Define the structure of a circle in 2D space
typedef struct circle {
  point_t center;
  double radius;
} circle_t;

// Function to calculate the distance between two points
double distance(point_t p1, point_t p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int is_on_line(point_t p, line_t l) {
  return (distance(p, l.p1) + distance(p, l.p2) == distance(l.p1, l.p2));
}

// Function to check if a point is inside a circle
int is_inside_circle(point_t p, circle_t c) {
  return (distance(p, c.center) < c.radius);
}

// Function to print a point
void print_point(point_t p) {
  printf("(%.2f, %.2f)", p.x, p.y);
}

// Function to print a line
void print_line(line_t l) {
  printf("Line from ");
  print_point(l.p1);
  printf(" to ");
  print_point(l.p2);
  printf("\n");
}

// Function to print a circle
void print_circle(circle_t c) {
  printf("Circle with center at ");
  print_point(c.center);
  printf(" and radius %.2f\n", c.radius);
}

int main() {
  // Create a point
  point_t p1 = {1.0, 2.0};

  // Create a line
  line_t l1 = {{0.0, 0.0}, {3.0, 0.0}};

  // Create a circle
  circle_t c1 = {{1.5, 1.5}, 1.0};

  // Print the point
  printf("Point: ");
  print_point(p1);
  printf("\n");

  // Print the line
  printf("Line: ");
  print_line(l1);

  // Print the circle
  printf("Circle: ");
  print_circle(c1);

  // Check if the point is on the line
  int is_on_line_result = is_on_line(p1, l1);
  printf("Is the point on the line? ");
  if (is_on_line_result == 1) {
    printf("Yes\n");
  } else {
    printf("No\n");
  }

  // Check if the point is inside the circle
  int is_inside_circle_result = is_inside_circle(p1, c1);
  printf("Is the point inside the circle? ");
  if (is_inside_circle_result == 1) {
    printf("Yes\n");
  } else {
    printf("No\n");
  }

  return 0;
}