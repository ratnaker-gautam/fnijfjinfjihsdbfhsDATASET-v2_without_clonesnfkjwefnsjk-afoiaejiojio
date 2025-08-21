//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point a, b;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

Point point_new(double x, double y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Line line_new(Point a, Point b) {
    Line l;
    l.a = a;
    l.b = b;
    return l;
}

Circle circle_new(Point center, double radius) {
    Circle c;
    c.center = center;
    c.radius = radius;
    return c;
}

double point_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double line_length(Line l) {
    return point_distance(l.a, l.b);
}

double circle_area(Circle c) {
    return PI * pow(c.radius, 2);
}

int main() {
    Point p1 = point_new(0, 0);
    Point p2 = point_new(3, 4);
    Line l = line_new(p1, p2);
    Circle c = circle_new(p1, 5);

    printf("Point 1: (%f, %f)\n", p1.x, p1.y);
    printf("Point 2: (%f, %f)\n", p2.x, p2.y);
    printf("Line length: %f\n", line_length(l));
    printf("Circle area: %f\n", circle_area(c));

    return 0;
}