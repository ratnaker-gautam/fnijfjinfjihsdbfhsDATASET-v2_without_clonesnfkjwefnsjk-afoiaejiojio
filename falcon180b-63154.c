//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: future-proof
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

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    Point a = t.p1, b = t.p2, c = t.p3;
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    double s = (ab + bc + ca) / 2;

    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

void print_triangle(Triangle t) {
    Point a = t.p1, b = t.p2, c = t.p3;
    printf("(%f, %f) -> (%f, %f) -> (%f, %f)\n", a.x, a.y, b.x, b.y, c.x, c.y);
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 0};

    Triangle t = {p1, p2, p3};

    double area_t = area(t);

    printf("The area of the triangle is: %f\n", area_t);

    print_triangle(t);

    return 0;
}