//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: enthusiastic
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
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Triangle create_triangle(Point a, Point b, Point c) {
    Triangle t;
    t.a = a;
    t.b = b;
    t.c = c;
    return t;
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    return a + b + c;
}

int main() {
    Point p1 = create_point(0, 0);
    Point p2 = create_point(3, 4);
    Point p3 = create_point(6, 0);

    Triangle t = create_triangle(p1, p2, p3);

    printf("Area of the triangle: %.2f\n", area(t));
    printf("Perimeter of the triangle: %.2f\n", perimeter(t));

    return 0;
}