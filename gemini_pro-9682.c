//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Linus Torvalds
// Linus Torvalds-style Geometric algorithms example program

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define some useful macros
#define SQR(x) ((x) * (x))
#define CUBE(x) ((x) * (x) * (x))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
#define MAX(x, y) (((x) > (y)) ? (x) : (y))

// Define the structure of a point in 3D space
typedef struct {
  double x, y, z;
} point3d_t;

// Define the structure of a line segment in 3D space
typedef struct {
  point3d_t p1, p2;
} line_segment_t;

// Define the structure of a triangle in 3D space
typedef struct {
  point3d_t p1, p2, p3;
} triangle_t;

// Define the structure of a sphere in 3D space
typedef struct {
  point3d_t center;
  double radius;
} sphere_t;

// Define the structure of a bounding box in 3D space
typedef struct {
  point3d_t min, max;
} bounding_box_t;

// Define some useful functions
double distance(point3d_t p1, point3d_t p2) {
  return sqrt(SQR(p1.x - p2.x) + SQR(p1.y - p2.y) + SQR(p1.z - p2.z));
}

double area(triangle_t t) {
  double a = distance(t.p1, t.p2);
  double b = distance(t.p2, t.p3);
  double c = distance(t.p3, t.p1);
  double s = (a + b + c) / 2;
  return sqrt(s * (s - a) * (s - b) * (s - c));
}

double volume(sphere_t s) {
  return (4.0 / 3.0) * M_PI * CUBE(s.radius);
}

bounding_box_t bounding_box(triangle_t t) {
  bounding_box_t bb;
  bb.min.x = MIN(t.p1.x, MIN(t.p2.x, t.p3.x));
  bb.min.y = MIN(t.p1.y, MIN(t.p2.y, t.p3.y));
  bb.min.z = MIN(t.p1.z, MIN(t.p2.z, t.p3.z));
  bb.max.x = MAX(t.p1.x, MAX(t.p2.x, t.p3.x));
  bb.max.y = MAX(t.p1.y, MAX(t.p2.y, t.p3.y));
  bb.max.z = MAX(t.p1.z, MAX(t.p2.z, t.p3.z));
  return bb;
}

// Define the main function
int main(int argc, char *argv[]) {
  // Create a triangle
  triangle_t t = {
    {0.0, 0.0, 0.0},
    {1.0, 0.0, 0.0},
    {0.0, 1.0, 0.0}
  };

  // Print the area of the triangle
  printf("The area of the triangle is %f\n", area(t));

  // Create a sphere
  sphere_t s = {
    {0.0, 0.0, 0.0},
    1.0
  };

  // Print the volume of the sphere
  printf("The volume of the sphere is %f\n", volume(s));

  // Create a bounding box around the triangle
  bounding_box_t bb = bounding_box(t);

  // Print the bounding box
  printf("The bounding box of the triangle is: (%f, %f, %f) - (%f, %f, %f)\n",
         bb.min.x, bb.min.y, bb.min.z, bb.max.x, bb.max.y, bb.max.z);

  return 0;
}