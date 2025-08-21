//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
  return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to check if a point is inside a circle
int is_inside_circle(double x, double y, double center_x, double center_y, double radius) {
  return distance(x, y, center_x, center_y) <= radius;
}

// Function to calculate the area of a circle
double area_of_circle(double radius) {
  return M_PI * pow(radius, 2);
}

// Function to calculate the volume of a sphere
double volume_of_sphere(double radius) {
  return (4.0 / 3.0) * M_PI * pow(radius, 3);
}

int main() {
  // Declare variables
  double x1, y1, x2, y2;
  double center_x, center_y, radius;

  // Get input from user
  printf("Enter the coordinates of the first point (x1, y1): ");
  scanf("%lf %lf", &x1, &y1);
  printf("Enter the coordinates of the second point (x2, y2): ");
  scanf("%lf %lf", &x2, &y2);
  printf("Enter the coordinates of the circle's center (center_x, center_y): ");
  scanf("%lf %lf", &center_x, &center_y);
  printf("Enter the radius of the circle: ");
  scanf("%lf", &radius);

  // Calculate the distance between the two points
  double dist = distance(x1, y1, x2, y2);
  printf("The distance between the two points is: %.2lf\n", dist);

  // Check if the first point is inside the circle
  int is_inside = is_inside_circle(x1, y1, center_x, center_y, radius);
  if (is_inside) {
    printf("The first point is inside the circle.\n");
  } else {
    printf("The first point is outside the circle.\n");
  }

  // Calculate the area of the circle
  double area = area_of_circle(radius);
  printf("The area of the circle is: %.2lf\n", area);

  // Calculate the volume of the sphere
  double volume = volume_of_sphere(radius);
  printf("The volume of the sphere is: %.2lf\n", volume);

  return 0;
}