//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2, p3;
} Triangle;

Point create_point(double x, double y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Triangle create_triangle(Point p1, Point p2, Point p3) {
    Triangle t;
    t.p1 = p1;
    t.p2 = p2;
    t.p3 = p3;
    return t;
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    Point p1 = t.p1;
    Point p2 = t.p2;
    Point p3 = t.p3;

    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);

    double s = (a + b + c) / 2;

    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle t) {
    Point p1 = t.p1;
    Point p2 = t.p2;
    Point p3 = t.p3;

    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);

    return a + b + c;
}

int main() {
    Point p1 = create_point(0, 0);
    Point p2 = create_point(3, 4);
    Point p3 = create_point(6, 0);

    Triangle t = create_triangle(p1, p2, p3);

    double area_t = area(t);
    double perimeter_t = perimeter(t);

    printf("Area of the triangle: %lf\n", area_t);
    printf("Perimeter of the triangle: %lf\n", perimeter_t);

    return 0;
}