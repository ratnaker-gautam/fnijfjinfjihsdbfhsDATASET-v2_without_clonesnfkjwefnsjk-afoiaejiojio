//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: unmistakable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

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

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;

    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);

    double s = (a + b + c) / 2;

    return sqrt(s * (s - a) * (s - b) * (s - c));
}

void print_triangle(Triangle t) {
    printf("Triangle: (%lf, %lf) -> (%lf, %lf) -> (%lf, %lf)\n", t.a.x, t.a.y, t.b.x, t.b.y, t.c.x, t.c.y);
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {1, 0};
    Point p3 = {0, 1};

    Triangle t1 = {p1, p2, p3};

    double area1 = area(t1);

    printf("Area: %lf\n", area1);

    return 0;
}