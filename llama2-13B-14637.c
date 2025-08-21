//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: scientific
#include <stdio.h>
#include <math.h>

// Define constants and variables
const double PI = 3.14159;
const double E = 2.71828;
double a, b, c, d, e, f, g, h, i, j, k, l, m;

// Function to calculate the area of a circle
double circleArea(double radius) {
  return PI * radius * radius;
}

// Function to calculate the perimeter of a circle
double circlePerimeter(double radius) {
  return 2 * PI * radius;
}

// Function to calculate the area of a triangle
double triangleArea(double base, double height) {
  return base * height / 2;
}

// Function to calculate the perimeter of a triangle
double trianglePerimeter(double base, double height) {
  return base + height + base + height;
}

// Function to calculate the volume of a cylinder
double cylinderVolume(double radius, double height) {
  return PI * radius * radius * height;
}

// Function to calculate the surface area of a cylinder
double cylinderSurfaceArea(double radius, double height) {
  return 2 * PI * radius * radius + PI * height * height;
}

// Function to calculate the volume of a sphere
double sphereVolume(double radius) {
  return (4/3) * PI * radius * radius * radius;
}

// Function to calculate the surface area of a sphere
double sphereSurfaceArea(double radius) {
  return 4 * PI * radius * radius;
}

// Main program
int main() {
  // Define and calculate the values of a, b, c, and d
  a = 2;
  b = 3;
  c = 4;
  d = 5;
  e = triangleArea(a, b);
  f = trianglePerimeter(a, b);
  g = circleArea(c);
  h = circlePerimeter(c);
  i = cylinderVolume(c, d);
  j = cylinderSurfaceArea(c, d);
  k = sphereVolume(e);
  l = sphereSurfaceArea(e);
  m = (e / (2 * PI));

  // Print the results
  printf("Triangle area: %f\n", e);
  printf("Triangle perimeter: %f\n", f);
  printf("Circle area: %f\n", g);
  printf("Circle perimeter: %f\n", h);
  printf("Cylinder volume: %f\n", i);
  printf("Cylinder surface area: %f\n", j);
  printf("Sphere volume: %f\n", k);
  printf("Sphere surface area: %f\n", l);
  printf("Sphere radius: %f\n", m);

  return 0;
}