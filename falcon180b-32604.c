//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: creative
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

typedef struct {
    Point center;
    double radius;
} Circle;

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

void print_triangle(Triangle t) {
    printf("Triangle: ");
    print_point(t.p1);
    print_point(t.p2);
    print_point(t.p3);
}

void print_circle(Circle c) {
    printf("Circle: ");
    print_point(c.center);
    printf("Radius: %lf\n", c.radius);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double area(Triangle t) {
    double s = (t.p1.x + t.p2.x + t.p3.x) / 2;
    return sqrt(s * (s - t.p1.x) * (s - t.p2.x) * (s - t.p3.x));
}

double perimeter(Triangle t) {
    double s = (t.p1.x + t.p2.x + t.p3.x) / 2;
    return sqrt(s * (s - t.p1.x) + s * (s - t.p2.x) + s * (s - t.p3.x));
}

double circumference(Circle c) {
    return 2 * PI * c.radius;
}

int main() {
    Point p1 = {1, 2};
    Point p2 = {3, 4};
    Point p3 = {5, 6};

    Triangle t = {p1, p2, p3};

    Point c = {3, 4};
    double r = 5;

    Circle circle = {c, r};

    printf("Triangle:\n");
    print_triangle(t);
    printf("Area: %lf\n", area(t));
    printf("Perimeter: %lf\n", perimeter(t));

    printf("\nCircle:\n");
    print_circle(circle);
    printf("Circumference: %lf\n", circumference(circle));

    return 0;
}