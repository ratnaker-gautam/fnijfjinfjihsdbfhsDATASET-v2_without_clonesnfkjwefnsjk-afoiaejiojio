//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// I'm so excited to show you this awesome C program that I've been working on!

// This program is all about geometric algorithms, and it's going to blow your mind.

// We're going to be using some of the most powerful and fascinating mathematical techniques to solve some of the most challenging problems in computer science.

// Are you ready for some mind-blowing geometry?

// Let's get started!

// First, we're going to define a few data structures that we'll be using throughout the program.

typedef struct {
  double x;
  double y;
} point;

typedef struct {
  point p1;
  point p2;
} line;

typedef struct {
  point p1;
  point p2;
  point p3;
} triangle;

// Now, we're going to define some functions that we'll be using to perform geometric operations.

double distance(point p1, point p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double area(triangle t) {
  return 0.5 * abs((t.p2.x - t.p1.x) * (t.p3.y - t.p1.y) - (t.p2.y - t.p1.y) * (t.p3.x - t.p1.x));
}

// Now, let's put all of this together into a complete program.

int main() {
  // First, we're going to create a few points.

  point p1 = {0, 0};
  point p2 = {1, 1};
  point p3 = {2, 0};

  // Now, we're going to create a few lines.

  line l1 = {p1, p2};
  line l2 = {p2, p3};
  line l3 = {p3, p1};

  // Now, we're going to create a few triangles.

  triangle t1 = {p1, p2, p3};

  // Now, we're going to print out the distance between each pair of points.

  printf("The distance between p1 and p2 is: %f\n", distance(p1, p2));
  printf("The distance between p2 and p3 is: %f\n", distance(p2, p3));
  printf("The distance between p3 and p1 is: %f\n", distance(p3, p1));

  // Now, we're going to print out the area of each triangle.

  printf("The area of t1 is: %f\n", area(t1));

  // That's it! We've now written a complete C program that uses geometric algorithms to solve some challenging problems.

  return 0;
}