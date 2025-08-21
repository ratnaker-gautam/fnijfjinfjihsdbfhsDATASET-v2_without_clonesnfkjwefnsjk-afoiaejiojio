//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

void print_triangle(Triangle t) {
    printf("Triangle with points:\n");
    print_point(t.p1);
    print_point(t.p2);
    print_point(t.p3);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double area(Triangle t) {
    Point a = t.p1;
    Point b = t.p2;
    Point c = t.p3;

    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    double s = (ab + bc + ca) / 2; // semiperimeter

    return sqrt(s * (s - ab) * (s - bc) * (s - ca)); // Heron's formula
}

double perimeter(Triangle t) {
    Point a = t.p1;
    Point b = t.p2;
    Point c = t.p3;

    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    return ab + bc + ca;
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 0};

    Triangle t = {p1, p2, p3};

    print_triangle(t);

    printf("Area: %lf\n", area(t));
    printf("Perimeter: %lf\n", perimeter(t));

    return 0;
}