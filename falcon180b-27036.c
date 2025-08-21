//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point a, b, c;
} Triangle;

Point create_point(double x, double y) {
    Point p = {x, y};
    return p;
}

Triangle create_triangle(Point a, Point b, Point c) {
    Triangle t = {a, b, c};
    return t;
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    Point a = t.a, b = t.b, c = t.c;
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);
    double s = (ab + bc + ca) / 2;
    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

double perimeter(Triangle t) {
    Point a = t.a, b = t.b, c = t.c;
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);
    return ab + bc + ca;
}

void print_triangle(Triangle t) {
    Point a = t.a, b = t.b, c = t.c;
    printf("(%lf, %lf) -> (%lf, %lf) -> (%lf, %lf) -> (%lf, %lf)\n",
           a.x, a.y, b.x, b.y, c.x, c.y, a.x, a.y);
}

int main() {
    Point p1 = create_point(0, 0);
    Point p2 = create_point(1, 0);
    Point p3 = create_point(0, 1);
    Triangle t = create_triangle(p1, p2, p3);
    printf("Area: %lf\n", area(t));
    printf("Perimeter: %lf\n", perimeter(t));
    print_triangle(t);
    return 0;
}