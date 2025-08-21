//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: automated
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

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

struct Circle {
    struct Point center;
    double radius;
};

double distance(struct Point a, struct Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double perimeter(struct Triangle t) {
    double p = 0;
    p += distance(t.a, t.b);
    p += distance(t.b, t.c);
    p += distance(t.c, t.a);
    return p;
}

double area(struct Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double circumference(struct Circle c) {
    return 2 * M_PI * c.radius;
}

int main() {
    struct Point p1 = {1, 2};
    struct Point p2 = {3, 4};
    struct Point p3 = {5, 6};
    struct Point p4 = {7, 8};
    struct Point p5 = {9, 10};

    struct Line l1 = {p1, p2};
    struct Line l2 = {p3, p4};
    struct Line l3 = {p5, p1};

    struct Triangle t1 = {p1, p2, p3};
    struct Triangle t2 = {p4, p5, p1};

    struct Circle c1 = {p1, 5};

    printf("Distance between p1 and p2: %.2f\n", distance(p1, p2));
    printf("Perimeter of t1: %.2f\n", perimeter(t1));
    printf("Area of t1: %.2f\n", area(t1));
    printf("Circumference of c1: %.2f\n", circumference(c1));

    return 0;
}