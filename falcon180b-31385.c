//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: active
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

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

void print_triangle(Triangle t) {
    print_point(t.a);
    print_point(t.b);
    print_point(t.c);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double area(Triangle t) {
    double d1 = distance(t.a, t.b);
    double d2 = distance(t.b, t.c);
    double d3 = distance(t.c, t.a);

    double s = (d1 + d2 + d3) / 2;

    return sqrt(s * (s - d1) * (s - d2) * (s - d3));
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {1, 0};
    Point p3 = {0, 1};

    Triangle t = {p1, p2, p3};

    print_triangle(t);

    double a = area(t);

    printf("The area of the triangle is %lf\n", a);

    return 0;
}