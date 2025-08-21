//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Point {
    double x;
    double y;
};

struct Line {
    struct Point start;
    struct Point end;
};

struct Triangle {
    struct Point a;
    struct Point b;
    struct Point c;
};

double distance(struct Point p1, struct Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

double area(struct Triangle t) {
    struct Point a = t.a;
    struct Point b = t.b;
    struct Point c = t.c;

    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    double s = (ab + bc + ca) / 2;

    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

struct Triangle create_triangle(double x1, double y1, double x2, double y2, double x3, double y3) {
    struct Point a = {x1, y1};
    struct Point b = {x2, y2};
    struct Point c = {x3, y3};

    struct Triangle t = {a, b, c};
    return t;
}

int main() {
    struct Point p1 = {0, 0};
    struct Point p2 = {1, 0};
    struct Point p3 = {0, 1};

    struct Triangle t = create_triangle(p1.x, p1.y, p2.x, p2.y, p3.x, p3.y);

    printf("Area of triangle: %lf\n", area(t));

    return 0;
}