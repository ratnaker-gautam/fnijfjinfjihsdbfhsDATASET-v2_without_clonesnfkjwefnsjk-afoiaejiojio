//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

Point create_point(double x, double y) {
    Point p = {x, y};
    return p;
}

Triangle create_triangle(Point a, Point b, Point c) {
    Triangle t = {a, b, c};
    return t;
}

double distance_between_points(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dist = sqrt(dx * dx + dy * dy);
    return dist;
}

double area_of_triangle(Triangle t) {
    double a = distance_between_points(t.a, t.b);
    double b = distance_between_points(t.b, t.c);
    double c = distance_between_points(t.c, t.a);
    double s = (a + b + c) / 2;
    double area = sqrt(s * (s - a) * (s - b) * (s - c));
    return area;
}

int main() {
    Point p1 = create_point(0, 0);
    Point p2 = create_point(1, 0);
    Point p3 = create_point(0, 1);
    Triangle t = create_triangle(p1, p2, p3);
    double area = area_of_triangle(t);
    printf("The area of the triangle is %.2lf\n", area);
    return 0;
}