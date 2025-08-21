//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: medieval
// From the hallowed halls of the Castellum Arcanum, a geometric algorithm shall be forged for thy perusal and enlightenment.

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Declare thy structures and functions
typedef struct _Vector {
  float x, y;
} Vector;

typedef struct _Circle {
  Vector center;
  float radius;
} Circle;

Vector Vector_new(float x, float y) {
  Vector v;
  v.x = x;
  v.y = y;
  return v;
}

Vector Vector_add(Vector a, Vector b) {
  Vector c;
  c.x = a.x + b.x;
  c.y = a.y + b.y;
  return c;
}

Vector Vector_subtract(Vector a, Vector b) {
  Vector c;
  c.x = a.x - b.x;
  c.y = a.y - b.y;
  return c;
}

float Vector_magnitude(Vector v) {
  return sqrt(v.x * v.x + v.y * v.y);
}

Circle Circle_new(Vector center, float radius) {
  Circle c;
  c.center = center;
  c.radius = radius;
  return c;
}

float Circle_circumference(Circle c) {
  return 2 * 3.14159 * c.radius;
}

float Circle_area(Circle c) {
  return 3.14159 * c.radius * c.radius;
}

int main() {
  // In the shadowy depths of the castle, knights seek the answers to geometric mysteries.

  // Define thy circle
  Circle c = Circle_new(Vector_new(10.0, 15.0), 5.0);

  // Calculate the circumference and area
  float circumference = Circle_circumference(c);
  float area = Circle_area(c);

  // Hark! A squire approaches with the results
  printf("Circumference: %.2f units\n", circumference);
  printf("Area: %.2f square units\n", area);

  return 0;
}