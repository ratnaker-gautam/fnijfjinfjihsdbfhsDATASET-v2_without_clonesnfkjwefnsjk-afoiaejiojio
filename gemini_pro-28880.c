//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Declare a function to calculate the area of a triangle
double triangle_area(double base, double height) {
  return 0.5 * base * height;
}

// Declare a function to calculate the volume of a sphere
double sphere_volume(double radius) {
  return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

// Declare a function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
  return 4.0 * M_PI * pow(radius, 2);
}

// Declare a function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
  return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Declare a function to calculate the slope of a line
double slope(double x1, double y1, double x2, double y2) {
  return (y2 - y1) / (x2 - x1);
}

// Declare a function to calculate the y-intercept of a line
double y_intercept(double x1, double y1, double slope) {
  return y1 - slope * x1;
}

int main() {
  // Declare some variables
  double base, height, radius, x1, y1, x2, y2;

  // Prompt the user to enter the base and height of the triangle
  printf("Enter the base and height of the triangle: ");
  scanf("%lf %lf", &base, &height);

  // Calculate the area of the triangle
  double triangle_area_result = triangle_area(base, height);

  // Print the area of the triangle
  printf("The area of the triangle is: %lf\n", triangle_area_result);

  // Prompt the user to enter the radius of the sphere
  printf("Enter the radius of the sphere: ");
  scanf("%lf", &radius);

  // Calculate the volume of the sphere
  double sphere_volume_result = sphere_volume(radius);

  // Print the volume of the sphere
  printf("The volume of the sphere is: %lf\n", sphere_volume_result);

  // Calculate the surface area of the sphere
  double sphere_surface_area_result = sphere_surface_area(radius);

  // Print the surface area of the sphere
  printf("The surface area of the sphere is: %lf\n", sphere_surface_area_result);

  // Prompt the user to enter the coordinates of the two points
  printf("Enter the coordinates of the two points: ");
  scanf("%lf %lf %lf %lf", &x1, &y1, &x2, &y2);

  // Calculate the distance between the two points
  double distance_result = distance(x1, y1, x2, y2);

  // Print the distance between the two points
  printf("The distance between the two points is: %lf\n", distance_result);

  // Calculate the slope of the line
  double slope_result = slope(x1, y1, x2, y2);

  // Print the slope of the line
  printf("The slope of the line is: %lf\n", slope_result);

  // Calculate the y-intercept of the line
  double y_intercept_result = y_intercept(x1, y1, slope_result);

  // Print the y-intercept of the line
  printf("The y-intercept of the line is: %lf\n", y_intercept_result);

  return 0;
}