//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: retro
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point a, b, c;
} Triangle;

typedef struct {
    Point center;
    double radius;
} Circle;

Point create_point(double x, double y) {
    Point result = { x, y };
    return result;
}

Triangle create_triangle(Point a, Point b, Point c) {
    Triangle result = { a, b, c };
    return result;
}

Circle create_circle(Point center, double radius) {
    Circle result = { center, radius };
    return result;
}

double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double triangle_area(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double circle_area(Circle c) {
    return PI * pow(c.radius, 2);
}

double circle_perimeter(Circle c) {
    return 2 * PI * c.radius;
}

int main() {
    Point p1 = create_point(0, 0);
    Point p2 = create_point(3, 4);
    Point p3 = create_point(6, 0);
    Triangle t = create_triangle(p1, p2, p3);
    printf("Triangle area: %lf\n", triangle_area(t));

    Circle c = create_circle(p1, 2);
    printf("Circle area: %lf\n", circle_area(c));
    printf("Circle perimeter: %lf\n", circle_perimeter(c));

    return 0;
}