//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: random
#include <stdio.h>
#include <math.h>

int main() {
  // 1. Calculate the area of a circle.

  // - Prompt the user to input the radius of the circle.
  printf("Enter the radius of the circle: ");
  double radius;
  scanf("%lf", &radius);

  // - Calculate the area of the circle using the formula: A = πr².
  double area = M_PI * radius * radius;

  // - Print the area of the circle.
  printf("The area of the circle is: %lf\n", area);

  // 2. Calculate the volume of a sphere.

  // - Prompt the user to input the radius of the sphere.
  printf("Enter the radius of the sphere: ");
  scanf("%lf", &radius);

  // - Calculate the volume of the sphere using the formula: V = (4/3)πr³.
  double volume = (4.0 / 3.0) * M_PI * radius * radius * radius;

  // - Print the volume of the sphere.
  printf("The volume of the sphere is: %lf\n", volume);

  // 3. Calculate the distance between two points.

  // - Prompt the user to input the coordinates of the first point.
  printf("Enter the coordinates of the first point (x, y): ");
  double x1, y1;
  scanf("%lf %lf", &x1, &y1);

  // - Prompt the user to input the coordinates of the second point.
  printf("Enter the coordinates of the second point (x, y): ");
  double x2, y2;
  scanf("%lf %lf", &x2, &y2);

  // - Calculate the distance between the two points using the formula:
  //   distance = sqrt((x2 - x1)² + (y2 - y1)²)
  double distance = sqrt(pow((x2 - x1), 2) + pow((y2 - y1), 2));

  // - Print the distance between the two points.
  printf("The distance between the two points is: %lf\n", distance);

  return 0;
}