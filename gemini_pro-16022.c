//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point a, b;
} Line;

double dist(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double area(Line l1, Line l2) {
    double dx1 = l1.b.x - l1.a.x, dy1 = l1.b.y - l1.a.y;
    double dx2 = l2.b.x - l2.a.x, dy2 = l2.b.y - l2.a.y;
    return fabs(dx1 * dy2 - dx2 * dy1) / 2.0;
}

int intersect(Line l1, Line l2) {
    double dx1 = l1.b.x - l1.a.x, dy1 = l1.b.y - l1.a.y;
    double dx2 = l2.b.x - l2.a.x, dy2 = l2.b.y - l2.a.y;
    double det = dx1 * dy2 - dx2 * dy1;
    return det != 0.0;
}

int collinear(Line l1, Line l2) {
    double dx1 = l1.b.x - l1.a.x, dy1 = l1.b.y - l1.a.y;
    double dx2 = l2.b.x - l2.a.x, dy2 = l2.b.y - l2.a.y;
    return dx1 * dy2 == dx2 * dy1;
}

double angle(Line l1, Line l2) {
    double dx1 = l1.b.x - l1.a.x, dy1 = l1.b.y - l1.a.y;
    double dx2 = l2.b.x - l2.a.x, dy2 = l2.b.y - l2.a.y;
    return acos((dx1 * dx2 + dy1 * dy2) / (dist(l1.a, l1.b) * dist(l2.a, l2.b)));
}

int main() {
    Line l1 = {{1.0, 2.0}, {3.0, 4.0}};
    Line l2 = {{2.0, 3.0}, {4.0, 5.0}};
    printf("Distance: %.2f\n", dist(l1.a, l2.a));
    printf("Area: %.2f\n", area(l1, l2));
    printf("Intersect: %d\n", intersect(l1, l2));
    printf("Collinear: %d\n", collinear(l1, l2));
    printf("Angle: %.2f\n", angle(l1, l2));
    return 0;
}