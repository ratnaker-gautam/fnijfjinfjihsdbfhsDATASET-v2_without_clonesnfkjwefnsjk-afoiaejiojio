//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: interoperable
#include <stdio.h>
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
    printf("Triangle with vertices:\n");
    print_point(t.a);
    print_point(t.b);
    print_point(t.c);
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
    return sqrt(a * (b + c) / 2);
}

double perimeter(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    return a + b + c;
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 0};
    Triangle t1 = {p1, p2, p3};

    print_triangle(t1);
    printf("Area: %lf\n", area(t1));
    printf("Perimeter: %lf\n", perimeter(t1));

    return 0;
}