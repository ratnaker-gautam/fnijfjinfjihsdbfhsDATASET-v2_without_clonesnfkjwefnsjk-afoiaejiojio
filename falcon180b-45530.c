//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Ada Lovelace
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
} Line;

typedef struct {
    Point p;
    double r;
} Circle;

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx*dx + dy*dy);
}

double distance_to_line(Point p, Line l) {
    Point v = {l.p2.x - l.p1.x, l.p2.y - l.p1.y};
    Point w = {p.x - l.p1.x, p.y - l.p1.y};
    double d = fabs(v.x * w.y - v.y * w.x);
    return d / sqrt(v.x*v.x + v.y*v.y);
}

double area(Circle c) {
    return PI * c.r * c.r;
}

double perimeter(Circle c) {
    return 2 * PI * c.r;
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {1, 1};
    Point p3 = {2, 2};

    Line l1 = {{0, 0}, {1, 1}};
    Line l2 = {{1, 1}, {2, 2}};
    Line l3 = {{0, 0}, {2, 2}};

    Circle c1 = {{0, 0}, 1};
    Circle c2 = {{1, 1}, 1};
    Circle c3 = {{2, 2}, 1};

    printf("Distance between points p1 and p2: %.2f\n", distance(p1, p2));

    printf("Distance between point p3 and line l1: %.2f\n", distance_to_line(p3, l1));

    printf("Area of circle c1: %.2f\n", area(c1));
    printf("Perimeter of circle c1: %.2f\n", perimeter(c1));

    return 0;
}