//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: protected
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

Point create_point(double x, double y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Triangle create_triangle(Point p1, Point p2, Point p3) {
    Triangle t;
    t.p1 = p1;
    t.p2 = p2;
    t.p3 = p3;
    return t;
}

Circle create_circle(Point center, double radius) {
    Circle c;
    c.center = center;
    c.radius = radius;
    return c;
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx*dx + dy*dy);
}

double triangle_area(Triangle t) {
    Point p1 = t.p1;
    Point p2 = t.p2;
    Point p3 = t.p3;
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double circle_area(Circle c) {
    return PI * c.radius * c.radius;
}

double circle_circumference(Circle c) {
    return 2 * PI * c.radius;
}

int main() {
    Point p1 = create_point(0, 0);
    Point p2 = create_point(3, 4);
    Point p3 = create_point(6, 0);
    Triangle t = create_triangle(p1, p2, p3);
    printf("Triangle area: %.2f\n", triangle_area(t));

    Circle c = create_circle(p1, 5);
    printf("Circle area: %.2f\n", circle_area(c));
    printf("Circle circumference: %.2f\n", circle_circumference(c));

    return 0;
}