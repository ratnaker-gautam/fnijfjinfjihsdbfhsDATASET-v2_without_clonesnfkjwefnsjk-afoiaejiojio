//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: scientific
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the area of a circle
double circle_area(double radius) {
  return PI * radius * radius;
}

// Function to calculate the circumference of a circle
double circle_circumference(double radius) {
  return 2 * PI * radius;
}

// Function to calculate the volume of a sphere
double sphere_volume(double radius) {
  return (4 / 3) * PI * radius * radius * radius;
}

// Function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
  return 4 * PI * radius * radius;
}

// Function to calculate the volume of a cone
double cone_volume(double radius, double height) {
  return (1 / 3) * PI * radius * radius * height;
}

// Function to calculate the surface area of a cone
double cone_surface_area(double radius, double height) {
  return PI * radius * (radius + sqrt(height * height + radius * radius));
}

// Function to calculate the volume of a cylinder
double cylinder_volume(double radius, double height) {
  return PI * radius * radius * height;
}

// Function to calculate the surface area of a cylinder
double cylinder_surface_area(double radius, double height) {
  return 2 * PI * radius * (radius + height);
}

// Function to calculate the volume of a cube
double cube_volume(double side) {
  return side * side * side;
}

// Function to calculate the surface area of a cube
double cube_surface_area(double side) {
  return 6 * side * side;
}

// Function to calculate the volume of a rectangular prism
double rectangular_prism_volume(double length, double width, double height) {
  return length * width * height;
}

// Function to calculate the surface area of a rectangular prism
double rectangular_prism_surface_area(double length, double width, double height) {
  return 2 * (length * width + width * height + height * length);
}

// Function to calculate the volume of a triangular prism
double triangular_prism_volume(double base, double height, double depth) {
  return (1 / 2) * base * height * depth;
}

// Function to calculate the surface area of a triangular prism
double triangular_prism_surface_area(double base, double height, double depth) {
  return base * height + 2 * (base * depth + height * depth);
}

// Function to calculate the volume of a pyramid
double pyramid_volume(double base, double height) {
  return (1 / 3) * base * height;
}

// Function to calculate the surface area of a pyramid
double pyramid_surface_area(double base, double height) {
  return base * height + (1 / 2) * base * sqrt(4 * height * height + base * base);
}

int main() {
  // Example usage of the geometric algorithms

  // Calculate the area of a circle with a radius of 5
  double circle_area_result = circle_area(5);

  // Calculate the circumference of a circle with a radius of 5
  double circle_circumference_result = circle_circumference(5);

  // Calculate the volume of a sphere with a radius of 5
  double sphere_volume_result = sphere_volume(5);

  // Calculate the surface area of a sphere with a radius of 5
  double sphere_surface_area_result = sphere_surface_area(5);

  // Calculate the volume of a cone with a radius of 5 and a height of 10
  double cone_volume_result = cone_volume(5, 10);

  // Calculate the surface area of a cone with a radius of 5 and a height of 10
  double cone_surface_area_result = cone_surface_area(5, 10);

  // Calculate the volume of a cylinder with a radius of 5 and a height of 10
  double cylinder_volume_result = cylinder_volume(5, 10);

  // Calculate the surface area of a cylinder with a radius of 5 and a height of 10
  double cylinder_surface_area_result = cylinder_surface_area(5, 10);

  // Calculate the volume of a cube with a side length of 5
  double cube_volume_result = cube_volume(5);

  // Calculate the surface area of a cube with a side length of 5
  double cube_surface_area_result = cube_surface_area(5);

  // Calculate the volume of a rectangular prism with a length of 5, a width of 3, and a height of 2
  double rectangular_prism_volume_result = rectangular_prism_volume(5, 3, 2);

  // Calculate the surface area of a rectangular prism with a length of 5, a width of 3, and a height of 2
  double rectangular_prism_surface_area_result = rectangular_prism_surface_area(5, 3, 2);

  // Calculate the volume of a triangular prism with a base of 5, a height of 3, and a depth of 2
  double triangular_prism_volume_result = triangular_prism_volume(5, 3, 2);

  // Calculate the surface area of a triangular prism with a base of 5, a height of 3, and a depth of 2
  double triangular_prism_surface_area_result = triangular_prism_surface_area(5, 3, 2);

  // Calculate the volume of a pyramid with a base of 5 and a height of 10
  double pyramid_volume_result = pyramid_volume(5, 10);

  // Calculate the surface area of a pyramid with a base of 5 and a height of 10
  double pyramid_surface_area_result = pyramid_surface_area(5, 10);

  // Print the results
  printf("Circle area: %.2f\n", circle_area_result);
  printf("Circle circumference: %.2f\n", circle_circumference_result);
  printf("Sphere volume: %.2f\n", sphere_volume_result);
  printf("Sphere surface area: %.2f\n", sphere_surface_area_result);
  printf("Cone volume: %.2f\n", cone_volume_result);
  printf("Cone surface area: %.2f\n", cone_surface_area_result);
  printf("Cylinder volume: %.2f\n", cylinder_volume_result);
  printf("Cylinder surface area: %.2f\n", cylinder_surface_area_result);
  printf("Cube volume: %.2f\n", cube_volume_result);
  printf("Cube surface area: %.2f\n", cube_surface_area_result);
  printf("Rectangular prism volume: %.2f\n", rectangular_prism_volume_result);
  printf("Rectangular prism surface area: %.2f\n", rectangular_prism_surface_area_result);
  printf("Triangular prism volume: %.2f\n", triangular_prism_volume_result);
  printf("Triangular prism surface area: %.2f\n", triangular_prism_surface_area_result);
  printf("Pyramid volume: %.2f\n", pyramid_volume_result);
  printf("Pyramid surface area: %.2f\n", pyramid_surface_area_result);

  return 0;
}