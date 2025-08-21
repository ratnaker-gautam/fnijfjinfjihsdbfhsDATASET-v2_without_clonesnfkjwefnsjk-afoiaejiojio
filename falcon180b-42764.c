//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double x, y;
} Point;

typedef struct {
  Point p1, p2, p3;
} Triangle;

Triangle create_triangle(double x1, double y1, double x2, double y2, double x3, double y3) {
  Triangle t;
  t.p1.x = x1;
  t.p1.y = y1;
  t.p2.x = x2;
  t.p2.y = y2;
  t.p3.x = x3;
  t.p3.y = y3;
  return t;
}

double get_distance(Point a, Point b) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  return sqrt(dx * dx + dy * dy);
}

double get_area(Triangle t) {
  double a = get_distance(t.p1, t.p2);
  double b = get_distance(t.p2, t.p3);
  double c = get_distance(t.p3, t.p1);
  double s = (a + b + c) / 2;
  return sqrt(s * (s - a) * (s - b) * (s - c));
}

double get_perimeter(Triangle t) {
  double a = get_distance(t.p1, t.p2);
  double b = get_distance(t.p2, t.p3);
  double c = get_distance(t.p3, t.p1);
  return a + b + c;
}

int main() {
  Point p1, p2, p3;
  printf("Enter coordinates of first point: ");
  scanf("%lf %lf", &p1.x, &p1.y);
  printf("Enter coordinates of second point: ");
  scanf("%lf %lf", &p2.x, &p2.y);
  printf("Enter coordinates of third point: ");
  scanf("%lf %lf", &p3.x, &p3.y);

  Triangle t = create_triangle(p1.x, p1.y, p2.x, p2.y, p3.x, p3.y);

  double area = get_area(t);
  double perimeter = get_perimeter(t);

  printf("Area of triangle: %.2lf\n", area);
  printf("Perimeter of triangle: %.2lf\n", perimeter);

  return 0;
}